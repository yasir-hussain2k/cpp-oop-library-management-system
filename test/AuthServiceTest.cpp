#include "security/PasswordHasher.hpp"
#include "services/AuthService.hpp"
#include "services/SessionContext.hpp"
#include "InMemoryMemberRepository.hpp"
#include "gtest/gtest.h"

using lms::security::PasswordHasher;
using lms::services::AuthService;
using lms::services::LoginResult;
using lms::services::SessionContext;
using lms::test::InMemoryMemberRepository;

TEST(AuthServiceTest, RegisterAsPendingUser) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  int id = auth.registerUser("Alice", "alice", "pw", 100);
  EXPECT_EQ(id, 1);
  EXPECT_EQ(session.isAuthenticated(), false);
}

TEST(AuthServiceTest, PendingUserCannotLogin) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.registerUser("Alice", "alice", "pw", 100);
  LoginResult result = auth.login("alice", "pw", 200);
  EXPECT_EQ(result, LoginResult::PendingApproval);
  EXPECT_FALSE(session.isAuthenticated());
}

TEST(AuthServiceTest, CreateUserAsThenLogin) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.createUserAs("Student", 1, "Alice", "alice", "pw", 100);
  LoginResult result = auth.login("alice", "pw", 200);
  EXPECT_EQ(result, LoginResult::Success);
  EXPECT_TRUE(session.isAuthenticated());
  EXPECT_EQ(session.currentRole(), "Student");
}

TEST(AuthServiceTest, RejectsBadPassword) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.createUserAs("Student", 1, "Alice", "alice", "pw", 100);
  LoginResult result = auth.login("alice", "wrong", 200);
  EXPECT_EQ(result, LoginResult::InvalidCredentials);
  EXPECT_FALSE(session.isAuthenticated());
}

TEST(AuthServiceTest, InactiveUserCannotLogin) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.createUserAs("Student", 1, "Alice", "alice", "pw", 100);
  auth.setAccountActive(1, false);
  LoginResult result = auth.login("alice", "pw", 200);
  EXPECT_EQ(result, LoginResult::AccountInactive);
}

TEST(AuthServiceTest, RejectsDuplicateUsername) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.createUserAs("Student", 1, "Alice", "alice", "pw", 100);
  EXPECT_THROW(auth.createUserAs("Student", 2, "Bob", "alice", "pw2", 100),
               lms::exceptions::AuthenticationException);
}

TEST(AuthServiceTest, ResetPassword) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.createUserAs("Student", 1, "Alice", "alice", "pw", 100);
  EXPECT_TRUE(auth.resetPassword(1, "newpw"));
  EXPECT_EQ(auth.login("alice", "pw", 200), LoginResult::InvalidCredentials);
  EXPECT_EQ(auth.login("alice", "newpw", 200), LoginResult::Success);
}

TEST(AuthServiceTest, LoginUnknownUsernameReturnsInvalidCredentials) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  EXPECT_EQ(auth.login("ghost", "pw", 100), LoginResult::InvalidCredentials);
}