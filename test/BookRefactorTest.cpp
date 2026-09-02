#include "domain/items/Book.hpp"
#include "gtest/gtest.h"

using lms::domain::Book;

TEST(BookRefactorTest, RichConstructorStoresMetadata) {
  Book book(1, "T", "A", "Fiction", 1999, "A-12", 3);
  EXPECT_EQ(book.getGenre(), "Fiction");
  EXPECT_EQ(book.getPublicationYear(), 1999);
  EXPECT_EQ(book.getShelfLocation(), "A-12");
  EXPECT_EQ(book.getTotalCopies(), 3);
}

TEST(BookRefactorTest, LegacyIssueReturnStillWorks) {
  Book book(1, "T", "A");
  EXPECT_FALSE(book.getStatus());
  EXPECT_TRUE(book.issueBook());
  EXPECT_TRUE(book.getStatus());
  EXPECT_FALSE(book.issueBook());
  EXPECT_TRUE(book.returnBook());
  EXPECT_FALSE(book.getStatus());
}