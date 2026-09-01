#include "domain/users/Admin.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Librarian.hpp"
#include "domain/users/Student.hpp"
#include "domain/users/User.hpp"
#include "gtest/gtest.h"

using lms::domain::Admin;
using lms::domain::Faculty;
using lms::domain::Librarian;
using lms::domain::Student;
using lms::domain::User;

TEST(MemberTest, StudentLimits) {
  Student s(1, "S");
  EXPECT_EQ(s.getMaxBorrowLimit(), 3);
  EXPECT_EQ(s.getLoanDurationDays(), 14);
  EXPECT_EQ(s.getRole(), "Student");
}

TEST(MemberTest, FacultyLimits) {
  Faculty f(1, "F");
  EXPECT_EQ(f.getMaxBorrowLimit(), 10);
  EXPECT_EQ(f.getLoanDurationDays(), 30);
  EXPECT_EQ(f.getRole(), "Faculty");
}

TEST(MemberTest, AdminAndLibrarian) {
  Admin a(1, "A");
  Librarian l(1, "L");
  EXPECT_EQ(a.getRole(), "Admin");
  EXPECT_EQ(l.getRole(), "Librarian");
  EXPECT_EQ(a.getMaxBorrowLimit(), 0);
  EXPECT_EQ(l.getMaxBorrowLimit(), 0);
}

TEST(MemberTest, UserPendingRole) {
  User u(1, "U");
  EXPECT_EQ(u.getRole(), "User");
  EXPECT_EQ(u.getMaxBorrowLimit(), 0);
  EXPECT_EQ(u.getLoanDurationDays(), 0);
}

TEST(MemberTest, UserClone) {
  User u(1, "U");
  auto clone = u.clone();
  EXPECT_EQ(clone->getRole(), "User");
  EXPECT_EQ(clone->getId(), 1);
}

TEST(MemberTest, AuthMetadataSurvivesRoundTrip) {
  Student s(1, "S", "alice", "hash", true, 10, 20);
  EXPECT_EQ(s.getUsername(), "alice");
  EXPECT_EQ(s.getPasswordHash(), "hash");
  EXPECT_TRUE(s.isActive());
  s.setActive(false);
  EXPECT_FALSE(s.isActive());
}

TEST(MemberTest, ViolationCountDefault) {
  Student s(1, "S");
  EXPECT_EQ(s.getAccount().violationCount, 0);
}