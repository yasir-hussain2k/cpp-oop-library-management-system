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

TEST(CirculationServiceTest, CheckoutHappyPath) {
  Library lib;
  lib.addItem(std::make_unique<Book>(1, "T", "A", "", 0, "", 2));
  auto student = std::make_unique<Student>(1, "S");
  lib.addMember(std::move(student));

  InMemoryMemberRepository memberRepo;
  InMemoryLoanRepository loanRepo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(memberRepo, hasher, session);
  FineService fines(lib, memberRepo, guard);
  CirculationService circ(lib, loanRepo, fines, guard);

  // Login as the student via a password so RBAC works.
  memberRepo.add(Student(1, "S", "u", hasher.hash("pw", "salt"),
                          true, 0, 0));
  Student(1, "S").getAccount().passwordHash =
      hasher.hash("pw", "salt");  // ensure auth knows about us
  // Easier: log in via direct session manipulation for this unit test.
  session.login(std::make_shared<Student>(1, "S"), 0);

  auto loan = circ.checkoutItem(1, 1, 100);
  EXPECT_EQ(loan.itemId, 1);
  EXPECT_EQ(loan.memberId, 1);
}

TEST(CirculationServiceTest, QuotaExceeded) {
  Library lib;
  lib.addItem(std::make_unique<Book>(1, "T1", "A", "", 0, "", 1));
  lib.addItem(std::make_unique<Book>(2, "T2", "A", "", 0, "", 1));
  lib.addItem(std::make_unique<Book>(3, "T3", "A", "", 0, "", 1));
  lib.addItem(std::make_unique<Book>(4, "T4", "A", "", 0, "", 1));
  lib.addMember(std::make_unique<Student>(1, "S"));

  InMemoryMemberRepository memberRepo;
  InMemoryLoanRepository loanRepo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(memberRepo, hasher, session);
  FineService fines(lib, memberRepo, guard);
  CirculationService circ(lib, loanRepo, fines, guard);
  session.login(std::make_shared<Admin>(1, "A"), 0);

  circ.checkoutItem(1, 1, 0);
  circ.checkoutItem(1, 2, 0);
  circ.checkoutItem(1, 3, 0);
  EXPECT_THROW(circ.checkoutItem(1, 4, 0),
               lms::exceptions::LoanLimitExceededException);
}

TEST(CirculationServiceTest, ReturnAccruesFine) {
  Library lib;
  lib.addItem(std::make_unique<Book>(1, "T", "A"));
  lib.addMember(std::make_unique<Student>(1, "S"));

  InMemoryMemberRepository memberRepo;
  InMemoryLoanRepository loanRepo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(memberRepo, hasher, session);
  FineService fines(lib, memberRepo, guard);
  CirculationService circ(lib, loanRepo, fines, guard);
  session.login(std::make_shared<Admin>(1, "A"), 0);

  auto loan = circ.checkoutItem(1, 1, 0);
  const std::time_t longAgo = 0;
  auto returned = circ.returnItem(loan.loanId, longAgo);
  EXPECT_EQ(returned.status, lms::domain::LoanStatus::Overdue);
  EXPECT_GT(fines.getBalance(1), 0.0);
}