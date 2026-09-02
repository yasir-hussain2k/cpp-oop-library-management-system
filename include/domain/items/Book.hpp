#ifndef LMS_DOMAIN_BOOK_HPP
#define LMS_DOMAIN_BOOK_HPP

#include "domain/items/LibraryItem.hpp"

#include <memory>
#include <ostream>
#include <string>

namespace lms::domain {

/**
 * A printed book.  Inherits the polymorphic item contract from
 * `LibraryItem` and additionally stores author/genre/year/location metadata.
 *
 * The legacy single-copy `issueBook()`/`returnBook()`/`getStatus()` API is
 * preserved for backwards compatibility with the existing test suite: they
 * operate on a "primary copy" abstraction (succeed when at least one copy is
 * available, and reduce the available count to zero on issue, restore it to
 * one on return).
 */
class Book : public LibraryItem {
 public:
  Book(int id, const std::string& title, const std::string& author);

  Book(int id, const std::string& title, const std::string& author,
       std::string genre, int publicationYear, std::string shelfLocation,
       int totalCopies);

  std::unique_ptr<LibraryItem> clone() const override;
  void displayDetails(std::ostream& os) const override;
  double calculateFine(std::time_t /*now*/) const override;
  std::string typeName() const override { return "Book"; }

  const std::string& getAuthor() const noexcept { return author_; }
  void setAuthor(const std::string& author) { author_ = author; }

  const std::string& getGenre() const noexcept { return genre_; }
  void setGenre(const std::string& genre) { genre_ = genre; }

  int getPublicationYear() const noexcept { return publicationYear_; }
  void setPublicationYear(int year) { publicationYear_ = year; }

  const std::string& getShelfLocation() const noexcept { return shelfLocation_; }
  void setShelfLocation(const std::string& loc) { shelfLocation_ = loc; }

  /** Backwards-compatible single-copy API used by the legacy tests. */
  bool getStatus() const noexcept;
  bool issueBook();
  bool returnBook();

 private:
  std::string author_;
  std::string genre_;
  int publicationYear_;
  std::string shelfLocation_;
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_BOOK_HPP