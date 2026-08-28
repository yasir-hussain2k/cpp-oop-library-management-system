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
    FineService& fineService, security::AuthorizationGuard& guard)
    : library_(library),
      loanRepository_(loanRepository),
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

domain::LoanRecord CirculationService::checkoutItem(int userId, int itemId,
                                                    std::time_t now) {
  guard_.require(security::Permission::IssueBook);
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
  // Count current loans for the user.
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
  // Reduce available copies by one.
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

domain::LoanRecord CirculationService::returnItem(int loanId,
                                                  std::time_t now) {
  guard_.require(security::Permission::ReturnBook);
  ensureLoansLoaded();
  for (auto& loan : cachedLoans_) {
    if (loan.loanId == loanId && loan.status == domain::LoanStatus::Active) {
      // Restore an available copy.
      auto* item = library_.findItem(loan.itemId).value_or(nullptr);
      if (item) {
        if (auto* book = dynamic_cast<domain::Book*>(item)) {
          book->returnBook();
        } else {
          item->setAvailableCopies(item->getAvailableCopies() + 1);
        }
      }
      // Compute overdue fine.
      const long overdueDays = daysOverdue(loan.dueDate, now);
      loan.returnDate = now;
      loan.status = (overdueDays > 0) ? domain::LoanStatus::Overdue
                                       : domain::LoanStatus::Returned;
      if (overdueDays > 0 && item) {
        fineService_.applyPenalty(loan.memberId,
                                  item->calculateFine(now) * overdueDays);
      }
      // Persist via full rewrite.
      loanRepository_.saveAll(cachedLoans_);
      return loan;
    }
  }
  throw lms::exceptions::LoanNotFoundException(loanId);
}

void CirculationService::reserveItem(int userId, int itemId) {
  if (!library_.findItem(itemId).has_value()) {
    throw lms::exceptions::ItemNotFoundException(itemId);
  }
  reservations_[itemId].push_back(userId);
}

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

}  // namespace lms::services
