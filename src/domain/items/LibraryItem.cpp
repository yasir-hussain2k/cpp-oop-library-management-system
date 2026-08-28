#include "domain/items/LibraryItem.hpp"

#include <stdexcept>

namespace lms::domain {

LibraryItem::LibraryItem(int id, std::string title)
    : id_(id),
      title_(std::move(title)),
      totalCopies_(1),
      availableCopies_(1) {}

void LibraryItem::setTotalCopies(int total) {
  if (total < 0) {
    throw std::invalid_argument("totalCopies must be non-negative");
  }
  totalCopies_ = total;
  if (availableCopies_ > totalCopies_) {
    availableCopies_ = totalCopies_;
  }
}

void LibraryItem::setAvailableCopies(int available) {
  if (available < 0) {
    throw std::invalid_argument("availableCopies must be non-negative");
  }
  if (available > totalCopies_) {
    throw std::invalid_argument("availableCopies cannot exceed totalCopies");
  }
  availableCopies_ = available;
}

}  // namespace lms::domain