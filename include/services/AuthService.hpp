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
 * Outcome of a login attempt.  Drives the message the UI shows and whether a
 * session is created.
 */
enum class LoginResult {
  InvalidCredentials,
  AccountInactive,     // suspended or deactivated
  AccountBlocked,      // banned (repeated violations)
  PendingApproval,     // registered as `User`, awaiting an Admin-assigned role
  Success,
};

/**
 * Authentication coordinator.  Owns a reference to the member repository
 * and the password hasher; updates the active `SessionContext` on success.
 *
 * Registration always creates a pending `User` account (no role selected at
 * signup).  Role-specific account creation is available only through
 * `createUserAs`, which callers gate with the `ManageUsers` permission.
 */
class AuthService {
 public:
  AuthService(persistence::IMemberRepository& repository,
              security::PasswordHasher& hasher, SessionContext& session);

  /**
   * Verifies `username` / `password` against the repository.  On success
   * populates `session_` and returns `LoginResult::Success`.  Pending
   * `User` accounts, banned accounts and inactive accounts never create a
   * session.
   */
  LoginResult login(const std::string& username, const std::string& password,
                    std::time_t now);

  /** Clears the active session. */
  void logout();

  /**
   * Creates a new pending account with role `User` and an auto-assigned id.
   * Returns the new member id.  Throws `AuthenticationException` if the
   * username is already taken or required fields are missing.
   */
  int registerUser(const std::string& name, const std::string& username,
                   const std::string& password, std::time_t now);

  /**
   * Creates an account with an explicit role and id (Admin-driven, e.g. when
   * an admin provisions a Student/Librarian directly).
   */
  void createUserAs(const std::string& role, int id, const std::string& name,
                    const std::string& username, const std::string& password,
                    std::time_t now);

  /** Resets the password for `userId`; returns true on success. */
  bool resetPassword(int userId, const std::string& newPassword);

  /** Suspends or re-activates an account. */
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