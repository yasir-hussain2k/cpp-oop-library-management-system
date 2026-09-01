#ifndef LMS_SERVICES_SESSION_CONTEXT_HPP
#define LMS_SERVICES_SESSION_CONTEXT_HPP

#include "domain/users/Member.hpp"

#include <ctime>
#include <memory>
#include <string>

namespace lms::services {

/**
 * Process-wide container for the currently-authenticated user.  Owns the
 * authenticated member via `shared_ptr` so the active user is retained for
 * the lifetime of the session; services read the current role / id from it.
 */
class SessionContext {
 public:
  void login(std::shared_ptr<domain::Member> user, std::time_t now);
  void logout();

  bool isAuthenticated() const noexcept { return user_ != nullptr; }
  const domain::Member* currentUser() const;
  std::string currentRole() const;
  int currentUserId() const;

  std::time_t loginTime() const noexcept { return loginTime_; }

 private:
  std::shared_ptr<domain::Member> user_;
  std::time_t loginTime_{0};
};

}  // namespace lms::services

#endif  // LMS_SERVICES_SESSION_CONTEXT_HPP