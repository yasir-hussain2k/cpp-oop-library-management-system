#ifndef LMS_DOMAIN_MEMBER_HPP
#define LMS_DOMAIN_MEMBER_HPP

#include "domain/users/Account.hpp"

#include <ctime>
#include <memory>
#include <string>
#include <vector>

namespace lms::domain {

/**
 * Abstract base for any person (or staff role) that interacts with the
 * library.  The concrete subclass dictates the borrow limit, loan duration,
 * and the role name used by the permission matrix.
 */
class Member {
 public:
  Member() = default;
  Member(int id, std::string name);
  Member(int id, std::string name, std::string role);

  virtual ~Member() = default;

  Member(const Member&) = default;
  Member& operator=(const Member&) = default;
  Member(Member&&) noexcept = default;
  Member& operator=(Member&&) noexcept = default;

  int getId() const noexcept { return id_; }
  const std::string& getName() const noexcept { return name_; }
  void setName(const std::string& name) { name_ = name; }

  /**
   * Stable string identifying the role (used by the permission matrix).
   * Returns the value passed to the constructor; subclasses call
   * `setRole("Student")` etc. during construction.
   */
  std::string getRole() const { return role_; }
  void setRole(const std::string& newRole) { role_ = newRole; }

  // ---- Account metadata (added by Phase 1.3) -----------------------------
  const Account& getAccount() const noexcept { return account_; }
  Account& getAccount() noexcept { return account_; }
  void setAccount(const Account& account) { account_ = account; }

  const std::string& getUsername() const { return account_.username; }
  const std::string& getPasswordHash() const { return account_.passwordHash; }
  const std::string& getSalt() const { return account_.salt; }
  bool isActive() const noexcept { return account_.active; }
  void setActive(bool active) {
    account_.active = active;
    account_.updatedAt = std::time(nullptr);
  }
  AccountStatus getAccountStatus() const noexcept { return account_.status; }
  void setAccountStatus(AccountStatus status) {
    account_.status = status;
    account_.updatedAt = std::time(nullptr);
  }

  // ---- Role policy hooks (overridden by subclasses) ----------------------
  virtual int getMaxBorrowLimit() const = 0;
  virtual int getLoanDurationDays() const = 0;

  /** Polymorphic clone for prototype-friendly deep copies. */
  virtual std::unique_ptr<Member> clone() const = 0;

 protected:
  int id_{0};
  std::string name_;
  std::string role_{"Member"};
  Account account_;
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_MEMBER_HPP