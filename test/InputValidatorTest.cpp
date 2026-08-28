#include "utils/InputValidator.hpp"
#include "gtest/gtest.h"

#include <sstream>

using lms::utils::InputValidator;

TEST(InputValidatorTest, IntInRangeRecoversFromGarbage) {
  std::istringstream in("abc\n5\n");
  std::ostringstream out;
  const int v = InputValidator::getIntInRange(in, out, "> ", 1, 10);
  EXPECT_EQ(v, 5);
}

TEST(InputValidatorTest, NonEmptyLineRetriesOnEmpty) {
  std::istringstream in("\n\nhi\n");
  std::ostringstream out;
  EXPECT_EQ(InputValidator::getNonEmptyLine(in, out, "> "), "hi");
}