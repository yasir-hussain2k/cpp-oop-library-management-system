#ifndef LMS_DOMAIN_FACULTY_HPP
#define LMS_DOMAIN_FACULTY_HPP

#include "domain/users/Member.hpp"

#include <ctime>
#include <memory>
#include <string>
#include <vector>

namespace lms::domain {

/**
 * Faculty / academic-staff role.  Higher borrow quota and longer loan
 * duration than Students.  Currently carries no extra state beyond the
 * borrowed-item list.
 */
class Faculty : public Member {
 public:
  Faculty();
  explicit Faculty(int id, const std::string& name);
  Faculty(int id, const std::string& name, const std::string& username,
          const std::string& passwordHash, bool active,
          std::time_t createdAt, std::time_t updatedAt);

  int getMaxBorrowLimit() const override { return 10; }
  int getLoanDurationDays() const override { return 30; }

  std::unique_ptr<Member> clone() const override {
    return std::make_unique<Faculty>(*this);
  }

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

#endif  // LMS_DOMAIN_FACULTY_HPP