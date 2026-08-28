#include "domain/users/Admin.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Librarian.hpp"
#include "domain/users/Member.hpp"
#include "domain/users/Student.hpp"
#include "gtest/gtest.h"

using lms::domain::Admin;
using lms::domain::Faculty;
using lms::domain::Librarian;
using lms::domain::Member;
using lms::domain::Student;

TEST(MemberTest, ConstructorAndGetters) {
  Member member(1, "Alice");
  EXPECT_EQ(member.getId(), 1);
  EXPECT_EQ(member.getName(), "Alice");
}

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

TEST(MemberTest, AuthMetadataSurvivesRoundTrip) {
  Student s(1, "S", "alice", "hash", true, 10, 20);
  EXPECT_EQ(s.getUsername(), "alice");
  EXPECT_EQ(s.getPasswordHash(), "hash");
  EXPECT_TRUE(s.isActive());
  s.setActive(false);
  EXPECT_FALSE(s.isActive());
}