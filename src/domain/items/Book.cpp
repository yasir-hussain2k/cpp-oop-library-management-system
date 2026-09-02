#include "domain/items/Book.hpp"

#include <utility>

namespace lms::domain {

Book::Book(int id, const std::string& title, const std::string& author)
    : LibraryItem(id, title),
      author_(author),
      genre_(""),
      publicationYear_(0),
      shelfLocation_("") {}

Book::Book(int id, const std::string& title, const std::string& author,
           std::string genre, int publicationYear, std::string shelfLocation,
           int totalCopies)
    : LibraryItem(id, title),
      author_(author),
      genre_(std::move(genre)),
      publicationYear_(publicationYear),
      shelfLocation_(std::move(shelfLocation)) {
  setTotalCopies(totalCopies);
}

std::unique_ptr<LibraryItem> Book::clone() const {
  return std::make_unique<Book>(*this);
}

void Book::displayDetails(std::ostream& os) const {
  os << "[Book] id=" << getId() << " title=\"" << getTitle()
     << "\" author=\"" << author_ << "\" genre=\"" << genre_
     << "\" year=" << publicationYear_ << " shelf=\"" << shelfLocation_
     << "\" available=" << getAvailableCopies() << "/" << getTotalCopies();
}

double Book::calculateFine(std::time_t /*now*/) const {
  // Per-project convention: $0.50 per overdue day for books.
  return 0.50;
}

bool Book::getStatus() const noexcept {
  // Legacy semantics: a "book" is considered issued when no copies are
  // currently available.
  return !isAvailable();
}

bool Book::issueBook() {
  if (getAvailableCopies() <= 0) {
    return false;
  }
  setAvailableCopies(getAvailableCopies() - 1);
  return true;
}

bool Book::returnBook() {
  if (getAvailableCopies() >= getTotalCopies()) {
    return false;
  }
  setAvailableCopies(getAvailableCopies() + 1);
  return true;
}

}  // namespace lms::domain