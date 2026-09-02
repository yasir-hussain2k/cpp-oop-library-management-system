#ifndef LMS_DOMAIN_ADMIN_HPP
#define LMS_DOMAIN_ADMIN_HPP

#include "domain/users/Member.hpp"

#include <ctime>
#include <memory>
#include <string>

namespace lms::domain {

/**
 * System administrator role.  Used for user-management and full-access
 * privileged operations.
 */
class Admin : public Member {
 public:
  Admin();
  explicit Admin(int id, const std::string& name);
  Admin(int id, const std::string& name, const std::string& username,
        const std::string& passwordHash, bool active,
        std::time_t createdAt, std::time_t updatedAt);

  int getMaxBorrowLimit() const override { return 0; }
  int getLoanDurationDays() const override { return 0; }

  std::unique_ptr<Member> clone() const override {
    return std::make_unique<Admin>(*this);
  }
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_ADMIN_HPP