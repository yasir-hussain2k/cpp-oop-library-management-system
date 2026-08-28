#ifndef LMS_SERVICES_AUTH_SERVICE_HPP
#define LMS_SERVICES_AUTH_SERVICE_HPP

#include "domain/users/Member.hpp"
#include "exceptions/LibraryException.hpp"
#include "persistence/IMemberRepository.hpp"
#include "security/PasswordHasher.hpp"
#include "services/SessionContext.hpp"

#include <ctime>
#include <memory>
#include <string>

namespace lms::services {

/**
 * Authentication coordinator.  Owns a reference to the member repository
 * and the password hasher; updates the active `SessionContext` on success.
 */
class AuthService {
 public:
  AuthService(persistence::IMemberRepository& repository,
              security::PasswordHasher& hasher, SessionContext& session);

  /**
   * Verifies `username` / `password` against the repository.  On success,
   * populates `session_` and returns true.  On failure, returns false and
   * the session is untouched.
   */
  bool login(const std::string& username, const std::string& password,
             std::time_t now);

  /** Clears the active session. */
  void logout();

  /**
   * Creates a new member account.  Throws `AuthenticationException` if
   * `username` is already taken or the supplied data is incomplete.
   */
  void registerUser(const std::string& role, int id, const std::string& name,
                    const std::string& username, const std::string& password,
                    std::time_t now);

  /** Resets the password for `userId`; returns true on success. */
  bool resetPassword(int userId, const std::string& newPassword);

  /** Suspends or re-activates an account.  Requires Admin role. */
  void setAccountActive(int userId, bool active);

  /** Convenience: change the password for the currently logged-in user. */
  bool changeOwnPassword(const std::string& oldPassword,
                         const std::string& newPassword);

 private:
  persistence::IMemberRepository& repository_;
  security::PasswordHasher& hasher_;
  SessionContext& session_;
};

}  // namespace lms::services

#endif  // LMS_SERVICES_AUTH_SERVICE_HPP
