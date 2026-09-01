#include "exceptions/LibraryException.hpp"
#include "security/AuthorizationGuard.hpp"
#include "security/PasswordHasher.hpp"
#include "services/AuthService.hpp"
#include "services/SessionContext.hpp"
#include "services/UserService.hpp"
#include "gtest/gtest.h"
#include "InMemoryMemberRepository.hpp"

using lms::security::AuthorizationGuard;
using lms::security::PasswordHasher;
using lms::services::AuthService;
using lms::services::LoginResult;
using lms::services::SessionContext;
using lms::services::UserService;
using lms::test::InMemoryMemberRepository;

TEST(UserServiceTest, AssignRoleAllowsLogin) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(repo, hasher, session);
  UserService users(repo, auth, guard);

  int userId = auth.registerUser("Bob", "bob", "pw", 100);
  EXPECT_EQ(auth.login("bob", "pw", 200), LoginResult::PendingApproval);

  auth.createUserAs("Admin", 999, "Root", "root", "rootpw", 0);
  session.login(std::make_shared<lms::domain::Admin>(999, "Root"), 200);

  users.assignRole(userId, "Student");
  EXPECT_EQ(auth.login("bob", "pw", 300), LoginResult::Success);
  EXPECT_EQ(session.currentRole(), "Student");
}

TEST(UserServiceTest, AssignRolePreservesAccount) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(repo, hasher, session);
  UserService users(repo, auth, guard);

  int userId = auth.registerUser("Bob", "bob", "pw", 100);
  auth.createUserAs("Admin", 999, "Root", "root", "rootpw", 0);
  session.login(std::make_shared<lms::domain::Admin>(999, "Root"), 200);

  users.assignRole(userId, "Librarian");
  auto usersView = users.allUsers();
  const lms::domain::Member* bob = nullptr;
  for (const auto& m : usersView) {
    if (m->getId() == userId) bob = m.get();
  }
  ASSERT_NE(bob, nullptr);
  EXPECT_EQ(bob->getRole(), "Librarian");
  EXPECT_EQ(bob->getUsername(), "bob");
}

TEST(UserServiceTest, AssignRoleRejectsUnknown) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(repo, hasher, session);
  UserService users(repo, auth, guard);

  int userId = auth.registerUser("Bob", "bob", "pw", 100);
  auth.createUserAs("Admin", 999, "Root", "root", "rootpw", 0);
  session.login(std::make_shared<lms::domain::Admin>(999, "Root"), 200);

  EXPECT_THROW(users.assignRole(userId, "Admin"),
               lms::exceptions::InvalidInputException);
}

TEST(UserServiceTest, DeleteUserRemovesAccount) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(repo, hasher, session);
  UserService users(repo, auth, guard);

  int userId = auth.registerUser("Bob", "bob", "pw", 100);
  auth.createUserAs("Admin", 999, "Root", "root", "rootpw", 0);
  session.login(std::make_shared<lms::domain::Admin>(999, "Root"), 200);

  users.deleteUser(userId);
  EXPECT_EQ(auth.login("bob", "pw", 300), LoginResult::InvalidCredentials);
}

TEST(UserServiceTest, BanBlocksLoginAndUnbanRestores) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(repo, hasher, session);
  UserService users(repo, auth, guard);

  auth.createUserAs("Student", 1, "Bob", "bob", "pw", 100);
  auth.createUserAs("Admin", 999, "Root", "root", "rootpw", 0);
  session.login(std::make_shared<lms::domain::Admin>(999, "Root"), 200);

  EXPECT_EQ(auth.login("bob", "pw", 200), LoginResult::Success);
  session.logout();

  session.login(std::make_shared<lms::domain::Admin>(999, "Root"), 300);
  users.ban(1);
  EXPECT_EQ(auth.login("bob", "pw", 400), LoginResult::AccountBlocked);

  users.unban(1);
  EXPECT_EQ(auth.login("bob", "pw", 500), LoginResult::Success);
}

TEST(UserServiceTest, UnauthorizedAdminCannotManageUsers) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthorizationGuard guard(session);
  AuthService auth(repo, hasher, session);
  UserService users(repo, auth, guard);

  int userId = auth.registerUser("Bob", "bob", "pw", 100);
  session.login(std::make_shared<lms::domain::Student>(1, "Student"), 200);

  EXPECT_THROW(users.assignRole(userId, "Student"),
               lms::exceptions::UnauthorizedAccessException);
  EXPECT_THROW(users.deleteUser(userId),
               lms::exceptions::UnauthorizedAccessException);
}