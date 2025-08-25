#include "Member.hpp"
#include "gtest/gtest.h"

TEST(MemberTest, ConstructorAndGetters) {
  Member member(1, "Alice");
  EXPECT_EQ(member.getId(), 1);
  EXPECT_EQ(member.getName(), "Alice");
}
