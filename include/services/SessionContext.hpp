#ifndef LMS_SERVICES_SESSION_CONTEXT_HPP
#define LMS_SERVICES_SESSION_CONTEXT_HPP

#include "domain/users/Member.hpp"

#include <ctime>
#include <memory>
#include <string>

namespace lms::services {

/**
 * Process-wide container for the currently-authenticated user.  Holds a
 * non-owning `weak_ptr` to the member; the canonical member list lives in
 * the persistence layer.
 *
 * Intentionally not a singleton enforced by global state — instances are
 * passed by reference so the same code can be tested with a fresh session
 * in each test.
 */
class SessionContext {
 public:
  void login(std::shared_ptr<domain::Member> user, std::time_t now);
  void logout();

  bool isAuthenticated() const noexcept { return !user_.expired(); }
  const domain::Member* currentUser() const;
  std::string currentRole() const;
  int currentUserId() const;

  std::time_t loginTime() const noexcept { return loginTime_; }

 private:
  std::weak_ptr<domain::Member> user_;
  std::time_t loginTime_{0};
};

}  // namespace lms::services

#endif  // LMS_SERVICES_SESSION_CONTEXT_HPP