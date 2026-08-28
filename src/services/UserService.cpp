#include "services/UserService.hpp"

#include "exceptions/LibraryException.hpp"
#include "security/Permission.hpp"

#include <vector>

namespace lms::services {

UserService::UserService(persistence::MemberRepository& repository,
                         AuthService& authService,
                         security::AuthorizationGuard& guard)
    : repository_(repository), authService_(authService), guard_(guard) {}

void UserService::createUser(const std::string& role, int id,
                             const std::string& name,
                             const std::string& username,
                             const std::string& password, std::time_t now) {
  guard_.require(security::Permission::ManageUsers);
  authService_.registerUser(role, id, name, username, password, now);
}

void UserService::suspend(int userId) {
  guard_.require(security::Permission::ManageUsers);
  authService_.setAccountActive(userId, false);
}

void UserService::activate(int userId) {
  guard_.require(security::Permission::ManageUsers);
  authService_.setAccountActive(userId, true);
}

void UserService::block(int userId) {
  guard_.require(security::Permission::ManageUsers);
  authService_.setAccountActive(userId, false);
}

bool UserService::resetPassword(int userId,
                                 const std::string& newPassword) {
  guard_.require(security::Permission::ResetPassword);
  return authService_.resetPassword(userId, newPassword);
}

std::vector<const domain::Member*> UserService::allUsers() const {
  guard_.require(security::Permission::ViewMembers);
  std::vector<const domain::Member*> out;
  out.reserve(repository_.loadAll().size());
  for (auto& m : repository_.loadAll()) {
    out.push_back(m.get());
  }
  return out;
}

}  // namespace lms::services