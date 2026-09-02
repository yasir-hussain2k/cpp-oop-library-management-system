#include "Library.hpp"
#include "domain/users/Student.hpp"
#include "security/AuthorizationGuard.hpp"
#include "services/FineService.hpp"
#include "services/SessionContext.hpp"
#include "gtest/gtest.h"
#include "InMemoryBillingRepository.hpp"
#include "InMemoryMemberRepository.hpp"

using lms::domain::Student;
using lms::security::AuthorizationGuard;
using lms::services::FineService;
using lms::services::SessionContext;
using lms::test::InMemoryBillingRepository;
using lms::test::InMemoryMemberRepository;

TEST(FineServiceTest, PenaltyIncrementsBalanceAndLedger) {
  Library lib;
  auto s = std::make_unique<Student>(1, "S");
  s->applyPenalty(0.0);  // no-op, ensure baseline 0
  lib.addMember(std::move(s));

  InMemoryMemberRepository memberRepo;
  InMemoryBillingRepository billingRepo;
  SessionContext session;
  AuthorizationGuard guard(session);
  FineService fines(lib, memberRepo, billingRepo, guard);

  fines.applyPenalty(1, 5.0, "Late return");
  EXPECT_DOUBLE_EQ(fines.getBalance(1), 5.0);
  EXPECT_EQ(billingRepo.loadAll().size(), 1u);
  EXPECT_EQ(billingRepo.loadAll().front().type, lms::domain::BillingType::Penalty);
}

TEST(FineServiceTest, StatementAggregates) {
  Library lib;
  lib.addMember(std::make_unique<Student>(1, "S"));
  InMemoryMemberRepository memberRepo;
  InMemoryBillingRepository billingRepo;
  SessionContext session;
  AuthorizationGuard guard(session);
  FineService fines(lib, memberRepo, billingRepo, guard);

  fines.applyPenalty(1, 2.0, "Late");
  fines.applyPenalty(1, 3.0, "Damage");
  fines.payFine(1, 1.5);

  auto stmt = fines.statementFor(1);
  EXPECT_DOUBLE_EQ(stmt.totalPenalties, 5.0);
  EXPECT_DOUBLE_EQ(stmt.totalPaid, 1.5);
  EXPECT_DOUBLE_EQ(stmt.due, 3.5);
  EXPECT_EQ(stmt.memberName, "S");
}

TEST(FineServiceTest, AutoBlocksAfterThreeUnpaidViolations) {
  Library lib;
  lib.addMember(std::make_unique<Student>(1, "S"));
  InMemoryMemberRepository memberRepo;
  InMemoryBillingRepository billingRepo;
  SessionContext session;
  AuthorizationGuard guard(session);
  FineService fines(lib, memberRepo, billingRepo, guard);

  fines.applyPenalty(1, 1.0, "v1");
  fines.applyPenalty(1, 1.0, "v2");
  EXPECT_EQ(lib.findMember(1).value()->getAccount().violationCount, 2);
  EXPECT_TRUE(lib.findMember(1).value()->isActive());

  fines.applyPenalty(1, 1.0, "v3");
  auto* m = lib.findMember(1).value();
  EXPECT_EQ(m->getAccount().violationCount, 3);
  EXPECT_EQ(m->getAccountStatus(), lms::domain::AccountStatus::Blocked);
  EXPECT_FALSE(m->isActive());
}

TEST(FineServiceTest, PayingFullBalanceResetsViolations) {
  Library lib;
  lib.addMember(std::make_unique<Student>(1, "S"));
  InMemoryMemberRepository memberRepo;
  InMemoryBillingRepository billingRepo;
  SessionContext session;
  AuthorizationGuard guard(session);
  FineService fines(lib, memberRepo, billingRepo, guard);

  fines.applyPenalty(1, 4.0, "Late");
  fines.payFine(1, 4.0);
  auto* m = lib.findMember(1).value();
  EXPECT_DOUBLE_EQ(fines.getBalance(1), 0.0);
  EXPECT_EQ(m->getAccount().violationCount, 0);
}

TEST(FineServiceTest, AllStatementsCoversOnlyFinanciallyActiveMembers) {
  Library lib;
  lib.addMember(std::make_unique<Student>(1, "S"));
  lib.addMember(std::make_unique<lms::domain::Admin>(2, "A"));
  InMemoryMemberRepository memberRepo;
  InMemoryBillingRepository billingRepo;
  SessionContext session;
  AuthorizationGuard guard(session);
  FineService fines(lib, memberRepo, billingRepo, guard);

  fines.applyPenalty(1, 2.0, "Late");
  auto statements = fines.allStatements();
  ASSERT_EQ(statements.size(), 1u);
  EXPECT_EQ(statements.front().memberId, 1);
}