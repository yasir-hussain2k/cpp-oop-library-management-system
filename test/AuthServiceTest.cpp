#include "security/PasswordHasher.hpp"
#include "services/AuthService.hpp"
#include "services/SessionContext.hpp"
#include "InMemoryMemberRepository.hpp"
#include "gtest/gtest.h"

using lms::domain::Student;
using lms::security::PasswordHasher;
using lms::services::AuthService;
using lms::services::SessionContext;
using lms::test::InMemoryMemberRepository;

TEST(AuthServiceTest, RegisterThenLogin) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.registerUser("Student", 1, "Alice", "alice", "pw", 100);
  EXPECT_TRUE(auth.login("alice", "pw", 200));
  EXPECT_TRUE(session.isAuthenticated());
  EXPECT_EQ(session.currentRole(), "Student");
}

TEST(AuthServiceTest, RejectsBadPassword) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.registerUser("Student", 1, "Alice", "alice", "pw", 100);
  EXPECT_FALSE(auth.login("alice", "wrong", 200));
  EXPECT_FALSE(session.isAuthenticated());
}

TEST(AuthServiceTest, InactiveUserCannotLogin) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.registerUser("Student", 1, "Alice", "alice", "pw", 100);
  auth.setAccountActive(1, false);
  EXPECT_FALSE(auth.login("alice", "pw", 200));
}

TEST(AuthServiceTest, RejectsDuplicateUsername) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.registerUser("Student", 1, "Alice", "alice", "pw", 100);
  EXPECT_THROW(auth.registerUser("Student", 2, "Bob", "alice", "pw2", 100),
               lms::exceptions::AuthenticationException);
}

TEST(AuthServiceTest, ResetPassword) {
  InMemoryMemberRepository repo;
  PasswordHasher hasher;
  SessionContext session;
  AuthService auth(repo, hasher, session);

  auth.registerUser("Student", 1, "Alice", "alice", "pw", 100);
  EXPECT_TRUE(auth.resetPassword(1, "newpw"));
  EXPECT_FALSE(auth.login("alice", "pw", 200));
  EXPECT_TRUE(auth.login("alice", "newpw", 200));
}