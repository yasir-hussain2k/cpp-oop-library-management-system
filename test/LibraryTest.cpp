#include "Library.hpp"
#include "domain/items/Book.hpp"
#include "gtest/gtest.h"

using lms::domain::Book;

TEST(LibraryTest, AddBookAndList) {
  Library lib;
  lib.addBook(Book(1, "Book A", "Author A"));
  testing::internal::CaptureStdout();
  lib.listBooks();
  std::string output = testing::internal::GetCapturedStdout();
  EXPECT_NE(output.find("Book A"), std::string::npos);
}

TEST(LibraryTest, IssueAndReturnBook) {
  Library lib;
  lib.addBook(Book(1, "Book B", "Author B"));

  testing::internal::CaptureStdout();
  lib.issueBook(1);
  std::string issueOutput = testing::internal::GetCapturedStdout();
  EXPECT_NE(issueOutput.find("Book issued."), std::string::npos);

  testing::internal::CaptureStdout();
  lib.returnBook(1);
  std::string returnOutput = testing::internal::GetCapturedStdout();
  EXPECT_NE(returnOutput.find("Book returned."), std::string::npos);
}