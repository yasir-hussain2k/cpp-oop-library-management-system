#include "exceptions/LibraryException.hpp"
#include "gtest/gtest.h"

using namespace lms::exceptions;

TEST(ExceptionsTest, HierarchyAndMessages) {
  try {
    throw DuplicateItemException(7);
  } catch (const LibraryException& e) {
    EXPECT_NE(std::string(e.what()).find("7"), std::string::npos);
  }
  EXPECT_THROW(throw ItemNotFoundException(1), LibraryException);
  EXPECT_THROW(throw MemberNotFoundException(1), LibraryException);
  EXPECT_THROW(throw LoanLimitExceededException(1, 3), LibraryException);
  EXPECT_THROW(throw UnauthorizedAccessException("AddBook"), LibraryException);
  EXPECT_THROW(throw InvalidInputException("x"), LibraryException);
  EXPECT_THROW(throw AuthenticationException("y"), LibraryException);
}