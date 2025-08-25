#include "Book.hpp"
#include "gtest/gtest.h"

TEST(BookTest, ConstructorAndGetters) {
  Book book(1, "The Alchemist", "Paulo Coelho");
  EXPECT_EQ(book.getId(), 1);
  EXPECT_EQ(book.getTitle(), "The Alchemist");
  EXPECT_EQ(book.getAuthor(), "Paulo Coelho");
  EXPECT_FALSE(book.getStatus());
}

TEST(BookTest, IssueAndReturn) {
  Book book(2, "Sapiens", "Yuval Noah Harari");
  book.issueBook();
  EXPECT_TRUE(book.getStatus());

  book.returnBook();
  EXPECT_FALSE(book.getStatus());
}
