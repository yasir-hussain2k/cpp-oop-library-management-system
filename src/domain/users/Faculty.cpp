#include "domain/users/Faculty.hpp"

#include <algorithm>
#include <stdexcept>

namespace lms::domain {

Faculty::Faculty() : Member() { setRole("Faculty"); }

Faculty::Faculty(int id, const std::string& name)
    : Member(id, name, "Faculty") {}

Faculty::Faculty(int id, const std::string& name, const std::string& username,
                 const std::string& passwordHash, bool active,
                 std::time_t createdAt, std::time_t updatedAt)
    : Member(id, name, "Faculty") {
  account_.username = username;
  account_.passwordHash = passwordHash;
  account_.active = active;
  account_.createdAt = createdAt;
  account_.updatedAt = updatedAt;
}

void Faculty::addBorrowedItem(int itemId) {
  if (std::find(borrowedItemIds_.begin(), borrowedItemIds_.end(), itemId) ==
      borrowedItemIds_.end()) {
    borrowedItemIds_.push_back(itemId);
  }
}

void Faculty::removeBorrowedItem(int itemId) {
  borrowedItemIds_.erase(std::remove(borrowedItemIds_.begin(),
                                     borrowedItemIds_.end(), itemId),
                         borrowedItemIds_.end());
}

void Faculty::applyPenalty(double amount) {
  if (amount < 0.0) {
    throw std::invalid_argument("Penalty amount must be non-negative");
  }
  fineBalance_ += amount;
}

void Faculty::payFine(double amount) {
  if (amount < 0.0) {
    throw std::invalid_argument("Payment amount must be non-negative");
  }
  fineBalance_ = std::max(0.0, fineBalance_ - amount);
}

}  // namespace lms::domain