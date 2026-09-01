#include "services/FineService.hpp"

#include "domain/users/Account.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Member.hpp"
#include "domain/users/Student.hpp"
#include "exceptions/LibraryException.hpp"

#include <algorithm>
#include <ctime>
#include <unordered_set>

namespace lms::services {

FineService::FineService(Library& library,
                         persistence::IMemberRepository& repository,
                         persistence::IBillingRepository& billingRepository,
                         security::AuthorizationGuard& guard)
    : library_(library),
      repository_(repository),
      billingRepository_(billingRepository),
      guard_(guard) {}

double FineService::getBalance(int userId) const {
  for (const auto& m : library_.members()) {
    if (m->getId() == userId) {
      if (auto* s = dynamic_cast<domain::Student*>(m.get())) {
        return s->getFineBalance();
      }
      if (auto* f = dynamic_cast<domain::Faculty*>(m.get())) {
        return f->getFineBalance();
      }
      return 0.0;
    }
  }
  throw lms::exceptions::MemberNotFoundException(userId);
}

void FineService::payFine(int userId, double amount) {
  auto* member = library_.findMember(userId).value_or(nullptr);
  if (!member) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  if (amount < 0.0) {
    throw lms::exceptions::InvalidInputException(
        "Payment amount must be non-negative");
  }
  double balance = 0.0;
  if (auto* s = dynamic_cast<domain::Student*>(member)) {
    s->payFine(amount);
    balance = s->getFineBalance();
  } else if (auto* f = dynamic_cast<domain::Faculty*>(member)) {
    f->payFine(amount);
    balance = f->getFineBalance();
  } else {
    throw lms::exceptions::InvalidInputException(
        "This role does not accumulate fines");
  }
  recordBillingEntry(userId, 0, domain::BillingType::Payment,
                     "Payment", amount, std::time(nullptr));
  // Reset violations once the balance is fully settled.
  if (balance <= 0.0 && member->getAccount().violationCount > 0) {
    member->getAccount().violationCount = 0;
  }
  persistMembers();
}

void FineService::waiveFine(int userId, double amount,
                            const std::string& reason) {
  guard_.require(security::Permission::ResetPassword);  // admin-style act
  if (reason.empty()) {
    throw lms::exceptions::InvalidInputException(
        "Waiver reason must be non-empty");
  }
  payFine(userId, amount);
}

void FineService::applyPenalty(int userId, double amount,
                               const std::string& description) {
  if (amount <= 0.0) {
    return;
  }
  auto* member = library_.findMember(userId).value_or(nullptr);
  if (!member) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  bool balanceAfter = false;
  if (auto* s = dynamic_cast<domain::Student*>(member)) {
    s->applyPenalty(amount);
    balanceAfter = s->getFineBalance() > 0.0;
  } else if (auto* f = dynamic_cast<domain::Faculty*>(member)) {
    f->applyPenalty(amount);
    balanceAfter = f->getFineBalance() > 0.0;
  } else {
    return;
  }
  recordBillingEntry(userId, 0, domain::BillingType::Penalty,
                     description.empty() ? "Penalty" : description,
                     amount, std::time(nullptr));
  // Count an unpaid-penalty violation and auto-block at threshold.
  if (balanceAfter) {
    member->getAccount().violationCount++;
    if (member->getAccount().violationCount >= 3) {
      member->setAccountStatus(domain::AccountStatus::Blocked);
      member->setActive(false);
    }
  }
  persistMembers();
}

Statement FineService::statementFor(int userId) const {
  Statement stmt;
  stmt.memberId = userId;
  for (const auto& m : library_.members()) {
    if (m->getId() == userId) {
      stmt.memberName = m->getName();
      break;
    }
  }
  auto allRecords = billingRepository_.loadAll();
  for (const auto& rec : allRecords) {
    if (rec.memberId != userId) {
      continue;
    }
    stmt.records.push_back(rec);
    switch (rec.type) {
      case domain::BillingType::Charge:
        stmt.totalCharged += rec.amount;
        break;
      case domain::BillingType::Penalty:
        stmt.totalPenalties += rec.amount;
        stmt.totalCharged += rec.amount;
        break;
      case domain::BillingType::Payment:
        stmt.totalPaid += rec.amount;
        break;
    }
  }
  stmt.due = stmt.totalCharged - stmt.totalPaid;
  return stmt;
}

std::vector<Statement> FineService::allStatements() const {
  std::unordered_set<int> memberIds;
  for (const auto& m : library_.members()) {
    if (dynamic_cast<domain::Student*>(m.get()) ||
        dynamic_cast<domain::Faculty*>(m.get())) {
      memberIds.insert(m->getId());
    }
  }
  std::vector<Statement> out;
  out.reserve(memberIds.size());
  for (int id : memberIds) {
    Statement stmt = statementFor(id);
    if (!stmt.records.empty() || stmt.due > 0.0) {
      out.push_back(std::move(stmt));
    }
  }
  return out;
}

void FineService::persistMembers() {
  std::vector<const domain::Member*> view;
  view.reserve(library_.members().size());
  for (const auto& m : library_.members()) {
    view.push_back(m.get());
  }
  repository_.saveAll(view);
}

void FineService::recordBillingEntry(int memberId, int loanId,
                                     domain::BillingType type,
                                     const std::string& description,
                                     double amount, std::time_t now) {
  auto allRecords = billingRepository_.loadAll();
  int maxId = 0;
  for (const auto& r : allRecords) {
    maxId = std::max(maxId, r.recordId);
  }
  domain::BillingRecord rec;
  rec.recordId = maxId + 1;
  rec.memberId = memberId;
  rec.loanId = loanId;
  rec.type = type;
  rec.description = description;
  rec.amount = amount;
  rec.date = now;
  billingRepository_.add(rec);
}

}  // namespace lms::services