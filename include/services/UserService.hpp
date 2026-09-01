#ifndef LMS_SERVICES_USER_SERVICE_HPP
#define LMS_SERVICES_USER_SERVICE_HPP

#include "persistence/IMemberRepository.hpp"
#include "security/AuthorizationGuard.hpp"
#include "services/AuthService.hpp"

#include <ctime>
#include <memory>
#include <string>
#include <vector>

namespace lms::services {

/**
 * Administrator-facing user management service.  All entry points require
 * the `ManageUsers` permission via `AuthorizationGuard`.
 */
class UserService {
 public:
  UserService(persistence::IMemberRepository& repository,
              AuthService& authService,
              security::AuthorizationGuard& guard);

  void createUser(const std::string& role, const std::string& name,
                  const std::string& username, const std::string& password,
                  std::time_t now);

  /** Rebuilds a member as the given concrete role, preserving account
   *  metadata.  Valid targets: Student, Faculty, Librarian. */
  void assignRole(int userId, const std::string& newRole);

  void deleteUser(int userId);

  void suspend(int userId);
  void activate(int userId);

  void ban(int userId);
  void unban(int userId);

  bool resetPassword(int userId, const std::string& newPassword);

  /** Owned snapshots of every account (safe to retain). */
  std::vector<std::unique_ptr<domain::Member>> allUsers() const;

 private:
  persistence::IMemberRepository& repository_;
  AuthService& authService_;
  security::AuthorizationGuard& guard_;
};

}  // namespace lms::services

#endif  // LMS_SERVICES_USER_SERVICE_HPP