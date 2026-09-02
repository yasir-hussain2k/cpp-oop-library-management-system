#ifndef LMS_LIBRARY_HPP
#define LMS_LIBRARY_HPP

#include "domain/items/Book.hpp"
#include "domain/items/LibraryItem.hpp"
#include "domain/users/Member.hpp"

#include <memory>
#include <optional>
#include <vector>

/**
 * In-memory inventory + member list.  Holds items and members via
 * `unique_ptr` so the polymorphic ownership is unambiguous.  The
 * persistence layer reads from / writes to this object on startup and
 * shutdown.
 *
 * The class intentionally lives in the global namespace so the existing
 * test suite and main.cpp that reference `Library` directly keep
 * compiling without changes.
 */
class Library {
 public:
  Library() = default;
  Library(const Library&) = delete;
  Library& operator=(const Library&) = delete;

  // ---- Items ----------------------------------------------------------------
  void addItem(std::unique_ptr<lms::domain::LibraryItem> item);
  bool removeItem(int id);
  std::optional<lms::domain::LibraryItem*> findItem(int id);
  const std::vector<std::unique_ptr<lms::domain::LibraryItem>>& items() const
      noexcept {
    return items_;
  }

  // ---- Members --------------------------------------------------------------
  void addMember(std::unique_ptr<lms::domain::Member> member);
  std::optional<lms::domain::Member*> findMember(int id);
  const std::vector<std::unique_ptr<lms::domain::Member>>& members() const
      noexcept {
    return members_;
  }

  // ---- Legacy add/issue/return shims used by the existing tests & UI -----
  /**
   * Accepts a `lms::domain::Book` (the canonical Book) and registers it.
   * The legacy tests pass `Book` which is the shim-rebound alias.
   */
  void addBook(const lms::domain::Book& book);
  void addMember(const lms::domain::Member& member);
  bool issueBook(int bookId);
  bool returnBook(int bookId);

  /** Lists items to stdout in the legacy one-line-per-book format. */
  void listBooks() const;
  void listMembers() const;

 private:
  std::vector<std::unique_ptr<lms::domain::LibraryItem>> items_;
  std::vector<std::unique_ptr<lms::domain::Member>> members_;
};

#endif  // LMS_LIBRARY_HPP