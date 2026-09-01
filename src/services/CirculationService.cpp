#include "services/CirculationService.hpp"

#include "domain/items/Book.hpp"
#include "domain/users/Account.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Member.hpp"
#include "domain/users/Student.hpp"
#include "exceptions/LibraryException.hpp"
#include "security/Permission.hpp"

#include <algorithm>
#include <ctime>
#include <utility>

namespace lms::services {

CirculationService::CirculationService(
    Library& library, persistence::ILoanRepository& loanRepository,
    persistence::IRequestRepository& requestRepository,
    FineService& fineService, security::AuthorizationGuard& guard)
    : library_(library),
      loanRepository_(loanRepository),
      requestRepository_(requestRepository),
      fineService_(fineService),
      guard_(guard) {}

void CirculationService::ensureLoansLoaded() const {
  if (loansLoaded_) {
    return;
  }
  cachedLoans_ = loanRepository_.loadAll();
  loansLoaded_ = true;
}

namespace {

long secondsInDay = 24L * 60L * 60L;

long daysOverdue(std::time_t due, std::time_t now) {
  if (now <= due) {
    return 0;
  }
  return static_cast<long>((now - due) / secondsInDay);
}

}  // namespace

// ---- Direct checkout (Librarian/Staff) ---------------------------------------

domain::LoanRecord CirculationService::checkoutItem(int userId, int itemId,
                                                     std::time_t now) {
  guard_.require(security::Permission::IssueBook);
  return doCheckout(userId, itemId, now);
}

domain::LoanRecord CirculationService::doCheckout(int userId, int itemId,
                                                    std::time_t now) {
  auto* member = library_.findMember(userId).value_or(nullptr);
  if (!member) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  if (!member->isActive()) {
    throw lms::exceptions::AuthenticationException(
        "Member account is not active");
  }
  auto* item = library_.findItem(itemId).value_or(nullptr);
  if (!item) {
    throw lms::exceptions::ItemNotFoundException(itemId);
  }
  if (!item->isAvailable()) {
    throw lms::exceptions::ItemUnavailableException(itemId);
  }
  ensureLoansLoaded();
  int currentLoans = 0;
  for (const auto& l : cachedLoans_) {
    if (l.memberId == userId && l.status == domain::LoanStatus::Active) {
      ++currentLoans;
    }
  }
  if (currentLoans >= member->getMaxBorrowLimit()) {
    throw lms::exceptions::LoanLimitExceededException(
        userId, member->getMaxBorrowLimit());
  }
  if (auto* book = dynamic_cast<domain::Book*>(item)) {
    book->issueBook();
  } else {
    item->setAvailableCopies(item->getAvailableCopies() - 1);
  }
  domain::LoanRecord loan;
  loan.loanId = static_cast<int>(cachedLoans_.size()) + 1;
  loan.memberId = userId;
  loan.itemId = itemId;
  loan.checkoutDate = now;
  loan.dueDate = now + member->getLoanDurationDays() * secondsInDay;
  loan.status = domain::LoanStatus::Active;
  loanRepository_.add(loan);
  cachedLoans_.push_back(loan);
  return loan;
}

// ---- Return ------------------------------------------------------------------

domain::LoanRecord CirculationService::returnItem(int loanId,
                                                   std::time_t now) {
  guard_.require(security::Permission::ReturnBook);
  ensureLoansLoaded();
  for (auto& loan : cachedLoans_) {
    if (loan.loanId == loanId && loan.status == domain::LoanStatus::Active) {
      auto* item = library_.findItem(loan.itemId).value_or(nullptr);
      if (item) {
        if (auto* book = dynamic_cast<domain::Book*>(item)) {
          book->returnBook();
        } else {
          item->setAvailableCopies(item->getAvailableCopies() + 1);
        }
      }
      const long overdueDays = daysOverdue(loan.dueDate, now);
      loan.returnDate = now;
      loan.status = (overdueDays > 0) ? domain::LoanStatus::Overdue
                                       : domain::LoanStatus::Returned;
      if (overdueDays > 0 && item) {
        std::string desc = "Late return of item #" +
                           std::to_string(loan.itemId);
        fineService_.applyPenalty(loan.memberId,
                                  item->calculateFine(now) * overdueDays,
                                  desc);
      }
      loanRepository_.saveAll(cachedLoans_);
      return loan;
    }
  }
  throw lms::exceptions::LoanNotFoundException(loanId);
}

// ---- Reservation (unchanged) ------------------------------------------------

void CirculationService::reserveItem(int userId, int itemId) {
  if (!library_.findItem(itemId).has_value()) {
    throw lms::exceptions::ItemNotFoundException(itemId);
  }
  reservations_[itemId].push_back(userId);
}

// ---- Loan queries ------------------------------------------------------------

std::vector<domain::LoanRecord> CirculationService::activeLoansFor(
    int userId) const {
  ensureLoansLoaded();
  std::vector<domain::LoanRecord> out;
  for (const auto& l : cachedLoans_) {
    if (l.memberId == userId && l.status == domain::LoanStatus::Active) {
      out.push_back(l);
    }
  }
  return out;
}

std::vector<domain::LoanRecord> CirculationService::allLoans() const {
  ensureLoansLoaded();
  return cachedLoans_;
}

// ---- Issue requests ----------------------------------------------------------

domain::IssueRequest CirculationService::requestIssue(int userId, int itemId,
                                                       std::time_t now) {
  guard_.require(security::Permission::RequestItem);
  auto* member = library_.findMember(userId).value_or(nullptr);
  if (!member) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  if (!member->isActive()) {
    throw lms::exceptions::AuthenticationException(
        "Member account is not active");
  }
  auto* item = library_.findItem(itemId).value_or(nullptr);
  if (!item) {
    throw lms::exceptions::ItemNotFoundException(itemId);
  }
  auto existing = requestRepository_.loadAll();
  for (const auto& r : existing) {
    if (r.memberId == userId && r.itemId == itemId &&
        r.status == domain::RequestStatus::Pending) {
      throw lms::exceptions::InvalidInputException(
          "A pending request already exists for this item");
    }
  }
  int maxId = 0;
  for (const auto& r : existing) {
    maxId = std::max(maxId, r.requestId);
  }
  domain::IssueRequest req;
  req.requestId = maxId + 1;
  req.memberId = userId;
  req.itemId = itemId;
  req.requestDate = now;
  req.status = domain::RequestStatus::Pending;
  requestRepository_.add(req);
  return req;
}

std::vector<domain::IssueRequest> CirculationService::pendingRequests() const {
  auto all = requestRepository_.loadAll();
  std::vector<domain::IssueRequest> out;
  for (const auto& r : all) {
    if (r.status == domain::RequestStatus::Pending) {
      out.push_back(r);
    }
  }
  return out;
}

std::vector<domain::IssueRequest> CirculationService::requestsFor(
    int userId) const {
  auto all = requestRepository_.loadAll();
  std::vector<domain::IssueRequest> out;
  for (const auto& r : all) {
    if (r.memberId == userId) {
      out.push_back(r);
    }
  }
  return out;
}

domain::IssueRequest CirculationService::approveRequest(int requestId,
                                                         std::time_t now) {
  guard_.require(security::Permission::ApproveRequests);
  auto all = requestRepository_.loadAll();
  domain::IssueRequest* target = nullptr;
  for (auto& r : all) {
    if (r.requestId == requestId &&
        r.status == domain::RequestStatus::Pending) {
      target = &r;
      break;
    }
  }
  if (!target) {
    throw lms::exceptions::InvalidInputException(
        "Request not found or not pending");
  }
  target->status = domain::RequestStatus::Approved;
  target->decidedDate = now;
  // Underlying checkout — bypasses the IssueBook guard because we
  // hold ApproveRequests (Librarian) instead.
  doCheckout(target->memberId, target->itemId, now);
  requestRepository_.saveAll(all);
  return *target;
}

domain::IssueRequest CirculationService::rejectRequest(int requestId,
                                                        const std::string& note) {
  guard_.require(security::Permission::ApproveRequests);
  auto all = requestRepository_.loadAll();
  domain::IssueRequest* target = nullptr;
  for (auto& r : all) {
    if (r.requestId == requestId &&
        r.status == domain::RequestStatus::Pending) {
      target = &r;
      break;
    }
  }
  if (!target) {
    throw lms::exceptions::InvalidInputException(
        "Request not found or not pending");
  }
  target->status = domain::RequestStatus::Rejected;
  target->decidedDate = std::time(nullptr);
  target->note = note;
  requestRepository_.saveAll(all);
  return *target;
}

}  // namespace lms::services