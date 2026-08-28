#ifndef LMS_SECURITY_AUTHORIZATION_GUARD_HPP
#define LMS_SECURITY_AUTHORIZATION_GUARD_HPP

#include "security/Permission.hpp"
#include "services/SessionContext.hpp"

namespace lms::security {

/**
 * Throws `UnauthorizedAccessException` if the active session is not allowed
 * to perform `p`.  All privileged entry points in the service layer must
 * call this before doing any work.
 */
class AuthorizationGuard {
 public:
  explicit AuthorizationGuard(services::SessionContext& session)
      : session_(session) {}

  void require(Permission p) const;

  bool can(Permission p) const;

 private:
  services::SessionContext& session_;
};

}  // namespace lms::security

#endif  // LMS_SECURITY_AUTHORIZATION_GUARD_HPP