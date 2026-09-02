#ifndef LMS_DOMAIN_ACCOUNT_HPP
#define LMS_DOMAIN_ACCOUNT_HPP

#include <ctime>
#include <string>

namespace lms::domain {

/**
 * Lifecycle states for a member account.
 */
enum class AccountStatus { Active, Suspended, Blocked };

/**
 * Authentication metadata carried by every concrete Member.  Plaintext
 * passwords are never stored — only the salted hash and the salt that was
 * used to derive it.
 */
struct Account {
  std::string username;
  std::string passwordHash;
  std::string salt;
  bool active{true};
  std::time_t createdAt{0};
  std::time_t updatedAt{0};
  AccountStatus status{AccountStatus::Active};
  /** Count of unpaid late-return offences; reaching 3 auto-blocks the
   *  account.  Cleared when the balance is settled in full. */
  int violationCount{0};
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_ACCOUNT_HPP