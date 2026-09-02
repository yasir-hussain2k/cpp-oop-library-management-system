#include "Library.hpp"
#include "domain/items/Book.hpp"
#include "domain/users/Admin.hpp"
#include "domain/users/Student.hpp"
#include "exceptions/LibraryException.hpp"
#include "security/AuthorizationGuard.hpp"
#include "services/AuthService.hpp"
#include "services/CirculationService.hpp"
#include "services/FineService.hpp"
#include "services/SessionContext.hpp"
#include "security/PasswordHasher.hpp"
#include "gtest/gtest.h"
#include "InMemoryMemberRepository.hpp"
#include "InMemoryLoanRepository.hpp"
#include "InMemoryRequestRepository.hpp"
#include "InMemoryBillingRepository.hpp"

using lms::domain::Book;
using lms::domain::Student;
using lms::domain::Admin;
using lms::security::AuthorizationGuard;
using lms::security::PasswordHasher;
using lms::services::AuthService;
using lms::services::CirculationService;
using lms::services::FineService;
using lms::services::SessionContext;
using lms::test::InMemoryLoanRepository;
using lms::test::InMemoryMemberRepository;
using lms::test::InMemoryRequestRepository;
using lms::test::InMemoryBillingRepository;

namespace {

struct Harness {
  Library lib;
  InMemoryMemberRepository memberRepo;
  InMemoryLoanRepository loanRepo;
  InMemoryRequestRepository requestRepo;
  InMemoryBillingRepository billingRepo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard{session};
  AuthService auth{memberRepo, hasher, session};
  FineService fines{lib, memberRepo, billingRepo, guard};
  CirculationService circ{lib, loanRepo, requestRepo, fines, guard};

  // Retain a strong reference so the session's weak_ptr stays alive.
  std::shared_ptr<lms::domain::Member> keeper;

  void loginAsAdmin(std::time_t now = 0) {
    keeper = std::make_shared<Admin>(999, "Root");
    session.login(keeper, now);
  }
  void loginAsStudent(int id, std::time_t now = 0) {
    keeper = std::make_shared<Student>(id, "S");
    session.login(keeper, now);
  }
};

}  // namespace

TEST(CirculationServiceTest, CheckoutHappyPath) {
  Harness h;
  h.lib.addItem(std::make_unique<Book>(1, "T", "A", "", 0, "", 2));
  h.lib.addMember(std::make_unique<Student>(1, "S"));

  h.loginAsAdmin();
  auto loan = h.circ.checkoutItem(1, 1, 100);
  EXPECT_EQ(loan.itemId, 1);
  EXPECT_EQ(loan.memberId, 1);
}

TEST(CirculationServiceTest, QuotaExceeded) {
  Harness h;
  h.lib.addItem(std::make_unique<Book>(1, "T1", "A", "", 0, "", 1));
  h.lib.addItem(std::make_unique<Book>(2, "T2", "A", "", 0, "", 1));
  h.lib.addItem(std::make_unique<Book>(3, "T3", "A", "", 0, "", 1));
  h.lib.addItem(std::make_unique<Book>(4, "T4", "A", "", 0, "", 1));
  h.lib.addMember(std::make_unique<Student>(1, "S"));

  h.loginAsAdmin();
  h.circ.checkoutItem(1, 1, 0);
  h.circ.checkoutItem(1, 2, 0);
  h.circ.checkoutItem(1, 3, 0);
  EXPECT_THROW(h.circ.checkoutItem(1, 4, 0),
               lms::exceptions::LoanLimitExceededException);
}

TEST(CirculationServiceTest, ReturnAccruesFine) {
  Harness h;
  h.lib.addItem(std::make_unique<Book>(1, "T", "A"));
  h.lib.addMember(std::make_unique<Student>(1, "S"));

  h.loginAsAdmin();
  auto loan = h.circ.checkoutItem(1, 1, 0);
  const std::time_t later = 30 * 24 * 60 * 60;  // 30 days (> 14-day loan)
  auto returned = h.circ.returnItem(loan.loanId, later);
  EXPECT_EQ(returned.status, lms::domain::LoanStatus::Overdue);
  EXPECT_GT(h.fines.getBalance(1), 0.0);
}

TEST(CirculationServiceTest, RequestIssue) {
  Harness h;
  h.lib.addItem(std::make_unique<Book>(1, "T", "A", "", 0, "", 2));
  h.lib.addMember(std::make_unique<Student>(1, "S"));

  h.loginAsStudent(1);
  auto req = h.circ.requestIssue(1, 1, 100);
  EXPECT_EQ(req.status, lms::domain::RequestStatus::Pending);
  EXPECT_EQ(h.circ.pendingRequests().size(), 1u);
}

TEST(CirculationServiceTest, ApproveRequestCreatesLoan) {
  Harness h;
  h.lib.addItem(std::make_unique<Book>(1, "T", "A", "", 0, "", 1));
  h.lib.addMember(std::make_unique<Student>(1, "S"));

  h.loginAsStudent(1);
  auto req = h.circ.requestIssue(1, 1, 100);

  h.loginAsAdmin();
  auto approved = h.circ.approveRequest(req.requestId, 200);
  EXPECT_EQ(approved.status, lms::domain::RequestStatus::Approved);
  EXPECT_EQ(h.circ.activeLoansFor(1).size(), 1u);
}

TEST(CirculationServiceTest, RejectRequest) {
  Harness h;
  h.lib.addItem(std::make_unique<Book>(1, "T", "A", "", 0, "", 0));
  h.lib.addMember(std::make_unique<Student>(1, "S"));

  h.loginAsStudent(1);
  auto req = h.circ.requestIssue(1, 1, 100);

  h.loginAsAdmin();
  auto rejected = h.circ.rejectRequest(req.requestId, "No copies available");
  EXPECT_EQ(rejected.status, lms::domain::RequestStatus::Rejected);
  EXPECT_EQ(h.circ.pendingRequests().size(), 0u);
}