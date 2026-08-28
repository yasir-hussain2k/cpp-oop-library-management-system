#include "services/AuthService.hpp"

#include "domain/users/Account.hpp"
#include "domain/users/Admin.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Librarian.hpp"
#include "domain/users/Student.hpp"
#include "exceptions/LibraryException.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace lms::services {

namespace {

std::unique_ptr<domain::Member> makeMember(const std::string& role, int id,
                                           const std::string& name) {
  if (role == "Student")   return std::make_unique<domain::Student>(id, name);
  if (role == "Faculty")   return std::make_unique<domain::Faculty>(id, name);
  if (role == "Librarian") return std::make_unique<domain::Librarian>(id, name);
  if (role == "Admin")     return std::make_unique<domain::Admin>(id, name);
  throw lms::exceptions::InvalidInputException("Unknown role: " + role);
}

}  // namespace

AuthService::AuthService(persistence::IMemberRepository& repository,
                         security::PasswordHasher& hasher,
                         SessionContext& session)
    : repository_(repository), hasher_(hasher), session_(session) {}

bool AuthService::login(const std::string& username,
                        const std::string& password, std::time_t now) {
  auto members = repository_.loadAll();
  for (auto& member : members) {
    if (member->getUsername() == username) {
      if (!member->isActive()) {
        return false;
      }
      const std::string expected =
          hasher_.hash(password, member->getSalt());
      if (expected == member->getPasswordHash()) {
        std::shared_ptr<domain::Member> shared =
            std::move(member);  // transfer ownership into the session
        session_.login(shared, now);
        return true;
      }
      return false;
    }
  }
  return false;
}

void AuthService::logout() { session_.logout(); }

void AuthService::registerUser(const std::string& role, int id,
                               const std::string& name,
                               const std::string& username,
                               const std::string& password, std::time_t now) {
  if (username.empty() || password.empty()) {
    throw lms::exceptions::InvalidInputException(
        "Username and password are required");
  }
  auto members = repository_.loadAll();
  for (const auto& existing : members) {
    if (existing->getUsername() == username) {
      throw lms::exceptions::AuthenticationException(
          "Username already taken: " + username);
    }
  }
  auto member = makeMember(role, id, name);
  member->getAccount().username = username;
  const auto hashed = hasher_.hashWithNewSalt(password);
  member->getAccount().passwordHash = hashed.hash;
  member->getAccount().salt = hashed.salt;
  member->getAccount().createdAt = now;
  member->getAccount().updatedAt = now;
  member->getAccount().active = true;

  // Persist the new account.
  std::vector<const domain::Member*> view;
  view.reserve(members.size() + 1);
  for (const auto& m : members) {
    view.push_back(m.get());
  }
  // Take a stable copy because `member` must outlive the save call.
  auto keeper = std::shared_ptr<domain::Member>(std::move(member));
  view.push_back(keeper.get());
  repository_.saveAll(view);
  // We intentionally do not auto-login the new user.
  (void)keeper;
}

bool AuthService::resetPassword(int userId,
                                const std::string& newPassword) {
  if (newPassword.empty()) {
    throw lms::exceptions::InvalidInputException(
        "New password must be non-empty");
  }
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool found = false;
  for (auto& m : members) {
    if (m->getId() == userId) {
      const auto hashed = hasher_.hashWithNewSalt(newPassword);
      m->getAccount().passwordHash = hashed.hash;
      m->getAccount().salt = hashed.salt;
      m->getAccount().updatedAt = std::time(nullptr);
      found = true;
    }
    view.push_back(m.get());
  }
  if (!found) {
    return false;
  }
  repository_.saveAll(view);
  return true;
}

void AuthService::setAccountActive(int userId, bool active) {
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool found = false;
  for (auto& m : members) {
    if (m->getId() == userId) {
      m->setActive(active);
      found = true;
    }
    view.push_back(m.get());
  }
  if (!found) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  repository_.saveAll(view);
}

bool AuthService::changeOwnPassword(const std::string& oldPassword,
                                    const std::string& newPassword) {
  if (!session_.isAuthenticated()) {
    throw lms::exceptions::AuthenticationException("Not logged in");
  }
  const int uid = session_.currentUserId();
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool changed = false;
  for (auto& m : members) {
    if (m->getId() == uid) {
      const std::string expected = hasher_.hash(oldPassword, m->getSalt());
      if (expected != m->getPasswordHash()) {
        return false;
      }
      const auto hashed = hasher_.hashWithNewSalt(newPassword);
      m->getAccount().passwordHash = hashed.hash;
      m->getAccount().salt = hashed.salt;
      m->getAccount().updatedAt = std::time(nullptr);
      changed = true;
    }
    view.push_back(m.get());
  }
  if (!changed) {
    return false;
  }
  repository_.saveAll(view);
  return true;
}

}  // namespace lms::services
