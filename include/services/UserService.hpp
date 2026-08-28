#ifndef LMS_SERVICES_USER_SERVICE_HPP
#define LMS_SERVICES_USER_SERVICE_HPP

#include "persistence/MemberRepository.hpp"
#include "security/AuthorizationGuard.hpp"
#include "services/AuthService.hpp"

#include <string>

namespace lms::services {

/**
 * Administrator-facing user management service.  All entry points require
 * the `ManageUsers` permission.
 */
class UserService {
 public:
  UserService(persistence::MemberRepository& repository,
              AuthService& authService,
              security::AuthorizationGuard& guard);

  void createUser(const std::string& role, int id, const std::string& name,
                  const std::string& username, const std::string& password,
                  std::time_t now);

  void suspend(int userId);
  void activate(int userId);
  void block(int userId);

  bool resetPassword(int userId, const std::string& newPassword);

  std::vector<const domain::Member*> allUsers() const;

 private:
  persistence::MemberRepository& repository_;
  AuthService& authService_;
  security::AuthorizationGuard& guard_;
};

}  // namespace lms::services

#endif  // LMS_SERVICES_USER_SERVICE_HPP