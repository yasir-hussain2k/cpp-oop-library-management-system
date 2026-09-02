#ifndef LMS_DOMAIN_STUDENT_HPP
#define LMS_DOMAIN_STUDENT_HPP

#include "domain/items/LibraryItem.hpp"
#include "domain/users/Member.hpp"

#include <ctime>
#include <memory>
#include <string>
#include <vector>

namespace lms::domain {

/**
 * Student role.  Carries an outstanding fine balance and the list of items
 * currently checked out (held as non-owning pointers to keep the canonical
 * inventory in `Library`).
 */
class Student : public Member {
 public:
  Student();
  explicit Student(int id, const std::string& name);
  Student(int id, const std::string& name, const std::string& username,
          const std::string& passwordHash, bool active,
          std::time_t createdAt, std::time_t updatedAt);

  int getMaxBorrowLimit() const override { return 3; }
  int getLoanDurationDays() const override { return 14; }

  std::unique_ptr<Member> clone() const override {
    return std::make_unique<Student>(*this);
  }

  /**
   * Legacy stub still consumed by some old callers; returns a human-readable
   * status string.  The canonical flow now goes through `CirculationService`.
   */
  std::string requestBook(int bookId) const;

  const std::vector<int>& getBorrowedItemIds() const noexcept {
    return borrowedItemIds_;
  }
  void addBorrowedItem(int itemId);
  void removeBorrowedItem(int itemId);

  double getFineBalance() const noexcept { return fineBalance_; }
  void applyPenalty(double amount);
  void payFine(double amount);

 private:
  std::vector<int> borrowedItemIds_;
  double fineBalance_{0.0};
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_STUDENT_HPP