#ifndef LMS_DOMAIN_USER_HPP
#define LMS_DOMAIN_USER_HPP

#include "domain/users/Member.hpp"

#include <ctime>
#include <memory>
#include <string>

namespace lms::domain {

/**
 * Pending role.  Every freshly registered account is created with this role;
 * it cannot borrow and cannot log in until an Admin assigns a permanent role
 * (Student / Faculty / Librarian).  Acts as the onboarding placeholder for
 * accounts awaiting approval.
 */
class User : public Member {
 public:
  User();
  explicit User(int id, const std::string& name);

  int getMaxBorrowLimit() const override { return 0; }
  int getLoanDurationDays() const override { return 0; }

  std::unique_ptr<Member> clone() const override {
    return std::make_unique<User>(*this);
  }
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_USER_HPP