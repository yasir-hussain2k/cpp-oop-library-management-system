#include "domain/users/Student.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace lms::domain {

Student::Student() : Member() { setRole("Student"); }

Student::Student(int id, const std::string& name)
    : Member(id, name, "Student") {}

Student::Student(int id, const std::string& name, const std::string& username,
                 const std::string& passwordHash, bool active,
                 std::time_t createdAt, std::time_t updatedAt)
    : Member(id, name, "Student") {
  account_.username = username;
  account_.passwordHash = passwordHash;
  account_.active = active;
  account_.createdAt = createdAt;
  account_.updatedAt = updatedAt;
}

std::string Student::requestBook(int bookId) const {
  return "Book request queued for ID " + std::to_string(bookId) + ".";
}

void Student::addBorrowedItem(int itemId) {
  if (std::find(borrowedItemIds_.begin(), borrowedItemIds_.end(), itemId) ==
      borrowedItemIds_.end()) {
    borrowedItemIds_.push_back(itemId);
  }
}

void Student::removeBorrowedItem(int itemId) {
  borrowedItemIds_.erase(std::remove(borrowedItemIds_.begin(),
                                     borrowedItemIds_.end(), itemId),
                         borrowedItemIds_.end());
}

void Student::applyPenalty(double amount) {
  if (amount < 0.0) {
    throw std::invalid_argument("Penalty amount must be non-negative");
  }
  fineBalance_ += amount;
}

void Student::payFine(double amount) {
  if (amount < 0.0) {
    throw std::invalid_argument("Payment amount must be non-negative");
  }
  fineBalance_ = std::max(0.0, fineBalance_ - amount);
}

}  // namespace lms::domain