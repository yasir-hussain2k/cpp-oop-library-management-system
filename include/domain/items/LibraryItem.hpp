#ifndef LMS_DOMAIN_LIBRARY_ITEM_HPP
#define LMS_DOMAIN_LIBRARY_ITEM_HPP

#include <ctime>
#include <iosfwd>
#include <memory>
#include <string>

namespace lms::domain {

/**
 * Abstract base for any item the library can lend or hold.
 *
 * Items are owned polymorphically via `std::unique_ptr<LibraryItem>` so the
 * container, the catalog service, and the UI layer never need to know the
 * concrete subtype.
 */
class LibraryItem {
 public:
  LibraryItem(int id, std::string title);
  virtual ~LibraryItem() = default;

  LibraryItem(const LibraryItem&) = default;
  LibraryItem& operator=(const LibraryItem&) = default;
  LibraryItem(LibraryItem&&) noexcept = default;
  LibraryItem& operator=(LibraryItem&&) noexcept = default;

  int getId() const noexcept { return id_; }
  const std::string& getTitle() const noexcept { return title_; }
  void setTitle(const std::string& title) { title_ = title; }

  int getTotalCopies() const noexcept { return totalCopies_; }
  int getAvailableCopies() const noexcept { return availableCopies_; }
  void setTotalCopies(int total);
  void setAvailableCopies(int available);

  /**
   * Returns true if at least one copy is currently available to be checked
   * out. Replaces the legacy single-book `isIssued` flag.
   */
  bool isAvailable() const noexcept { return availableCopies_ > 0; }

  /** Polymorphic, type-tagged clone (prototype-friendly copy). */
  virtual std::unique_ptr<LibraryItem> clone() const = 0;

  /** Human-readable, type-aware line-by-line detail. */
  virtual void displayDetails(std::ostream& os) const = 0;

  /**
   * Fine owed for one overdue day.
   * Each subclass sets its own daily rate (e.g. books vs. magazines).
   */
  virtual double calculateFine(std::time_t /*now*/) const = 0;

  /** Stable name of the concrete type, used for CSV type columns. */
  virtual std::string typeName() const = 0;

 protected:
  int id_;
  std::string title_;
  int totalCopies_;
  int availableCopies_;
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_LIBRARY_ITEM_HPP