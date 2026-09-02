#include "domain/items/Book.hpp"
#include "domain/items/LibraryItem.hpp"
#include "domain/items/Magazine.hpp"
#include "domain/items/ResearchPaper.hpp"
#include "gtest/gtest.h"

#include <memory>
#include <sstream>

using lms::domain::Book;
using lms::domain::LibraryItem;
using lms::domain::Magazine;
using lms::domain::ResearchPaper;

TEST(LibraryItemTest, PolymorphicDispatch) {
  std::unique_ptr<LibraryItem> item =
      std::make_unique<Book>(1, "T", "A");
  std::ostringstream os;
  item->displayDetails(os);
  EXPECT_NE(os.str().find("Book"), std::string::npos);
}

TEST(LibraryItemTest, CloneProducesIndependentCopy) {
  Book original(2, "T", "A");
  std::unique_ptr<LibraryItem> copy = original.clone();
  ASSERT_NE(copy, nullptr);
  EXPECT_EQ(copy->getId(), 2);
  EXPECT_EQ(copy->getTitle(), "T");
}

TEST(LibraryItemTest, SetCopiesValidates) {
  Book book(3, "T", "A");
  book.setTotalCopies(5);
  book.setAvailableCopies(5);
  EXPECT_THROW(book.setAvailableCopies(6), std::invalid_argument);
  EXPECT_THROW(book.setTotalCopies(-1), std::invalid_argument);
}

TEST(MagazineTest, FineRateIsLowerThanBook) {
  Book book(1, "t", "a");
  Magazine mag(2, "t", "ed", 1, 1, 2024);
  EXPECT_LT(mag.calculateFine(0), book.calculateFine(0));
}

TEST(ResearchPaperTest, FineIsZero) {
  ResearchPaper paper(1, "t", "doi", "journal", true);
  EXPECT_DOUBLE_EQ(paper.calculateFine(0), 0.0);
  EXPECT_TRUE(paper.isPeerReviewed());
  EXPECT_EQ(paper.typeName(), "ResearchPaper");
}