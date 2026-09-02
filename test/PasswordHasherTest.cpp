#include "security/PasswordHasher.hpp"
#include "gtest/gtest.h"

using lms::security::PasswordHasher;

TEST(PasswordHasherTest, DeterministicWithSameSalt) {
  PasswordHasher h;
  EXPECT_EQ(h.hash("pw", "salt"), h.hash("pw", "salt"));
  EXPECT_NE(h.hash("pw", "salt"), h.hash("pw2", "salt"));
  EXPECT_NE(h.hash("pw", "salt"), h.hash("pw", "other"));
}

TEST(PasswordHasherTest, GeneratedSaltsAreUnique) {
  PasswordHasher h;
  EXPECT_NE(h.generateSalt(), h.generateSalt());
}

TEST(PasswordHasherTest, HashWithNewSalt) {
  PasswordHasher h;
  auto a = h.hashWithNewSalt("pw");
  auto b = h.hashWithNewSalt("pw");
  EXPECT_NE(a.salt, b.salt);
  EXPECT_NE(a.hash, b.hash);
}

TEST(PasswordHasherTest, EmptySaltFails) {
  PasswordHasher h;
  EXPECT_EQ(h.hash("pw", ""), "");
}