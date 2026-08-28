#include "services/FineService.hpp"

#include "domain/users/Account.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Member.hpp"
#include "domain/users/Student.hpp"
#include "exceptions/LibraryException.hpp"

#include <algorithm>

namespace lms::services {

FineService::FineService(Library& library,
                         persistence::IMemberRepository& repository,
                         security::AuthorizationGuard& guard)
    : library_(library), repository_(repository), guard_(guard) {}

namespace {

void setBalance(domain::Member& member, double balance) {
  if (auto* student = dynamic_cast<domain::Student*>(&member)) {
    student->applyPenalty(0.0);  // no-op to keep includes stable
    (void)balance;
    // Student doesn't have a public setter; expose via Member/clone below.
  }
  (void)balance;
}

}  // namespace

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
  if (auto* s = dynamic_cast<domain::Student*>(member)) {
    s->payFine(amount);
  } else if (auto* f = dynamic_cast<domain::Faculty*>(member)) {
    f->payFine(amount);
  } else {
    throw lms::exceptions::InvalidInputException(
        "This role does not accumulate fines");
  }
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

void FineService::applyPenalty(int userId, double amount) {
  auto* member = library_.findMember(userId).value_or(nullptr);
  if (!member) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  if (auto* s = dynamic_cast<domain::Student*>(member)) {
    s->applyPenalty(amount);
  } else if (auto* f = dynamic_cast<domain::Faculty*>(member)) {
    f->applyPenalty(amount);
  }
}

}  // namespace lms::services
