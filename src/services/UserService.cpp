#include "services/UserService.hpp"

#include "domain/users/Admin.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Librarian.hpp"
#include "domain/users/Student.hpp"
#include "domain/users/User.hpp"
#include "exceptions/LibraryException.hpp"
#include "security/Permission.hpp"

#include <algorithm>
#include <vector>

namespace lms::services {

namespace {

std::unique_ptr<domain::Member> convertMember(const std::string& newRole,
                                               int id,
                                               const std::string& name) {
  if (newRole == "Student")   return std::make_unique<domain::Student>(id, name);
  if (newRole == "Faculty")   return std::make_unique<domain::Faculty>(id, name);
  if (newRole == "Librarian") return std::make_unique<domain::Librarian>(id, name);
  throw lms::exceptions::InvalidInputException(
      "Cannot assign role: " + newRole +
      ". Valid target roles: Student, Faculty, Librarian");
}

}  // namespace

UserService::UserService(persistence::IMemberRepository& repository,
                         AuthService& authService,
                         security::AuthorizationGuard& guard)
    : repository_(repository), authService_(authService), guard_(guard) {}

void UserService::createUser(const std::string& role,
                             const std::string& name,
                             const std::string& username,
                             const std::string& password, std::time_t now) {
  guard_.require(security::Permission::ManageUsers);
  auto members = repository_.loadAll();
  int maxId = 0;
  for (const auto& m : members) {
    maxId = std::max(maxId, m->getId());
  }
  authService_.createUserAs(role, maxId + 1, name, username, password, now);
}

void UserService::assignRole(int userId, const std::string& newRole) {
  guard_.require(security::Permission::ManageUsers);
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool found = false;
  for (auto& m : members) {
    if (m->getId() == userId) {
      if (m->getRole() == newRole) {
        // Already the requested role — persist unchanged and return.
        found = true;
        view.push_back(m.get());
        continue;
      }
      auto converted = convertMember(newRole, m->getId(), m->getName());
      converted->setAccount(m->getAccount());
      m = std::move(converted);
      found = true;
    }
    view.push_back(m.get());
  }
  if (!found) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  repository_.saveAll(view);
}

void UserService::deleteUser(int userId) {
  guard_.require(security::Permission::ManageUsers);
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool found = false;
  for (auto& m : members) {
    if (m->getId() == userId) {
      found = true;
      continue;  // omit from the saved list
    }
    view.push_back(m.get());
  }
  if (!found) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  repository_.saveAll(view);
}

void UserService::suspend(int userId) {
  guard_.require(security::Permission::ManageUsers);
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool found = false;
  for (auto& m : members) {
    if (m->getId() == userId) {
      m->setAccountStatus(domain::AccountStatus::Suspended);
      m->setActive(false);
      found = true;
    }
    view.push_back(m.get());
  }
  if (!found) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  repository_.saveAll(view);
}

void UserService::activate(int userId) {
  guard_.require(security::Permission::ManageUsers);
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool found = false;
  for (auto& m : members) {
    if (m->getId() == userId) {
      m->setAccountStatus(domain::AccountStatus::Active);
      m->setActive(true);
      found = true;
    }
    view.push_back(m.get());
  }
  if (!found) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  repository_.saveAll(view);
}

void UserService::ban(int userId) {
  guard_.require(security::Permission::ManageUsers);
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool found = false;
  for (auto& m : members) {
    if (m->getId() == userId) {
      m->setAccountStatus(domain::AccountStatus::Blocked);
      m->setActive(false);
      found = true;
    }
    view.push_back(m.get());
  }
  if (!found) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  repository_.saveAll(view);
}

void UserService::unban(int userId) {
  guard_.require(security::Permission::ManageUsers);
  auto members = repository_.loadAll();
  std::vector<const domain::Member*> view;
  bool found = false;
  for (auto& m : members) {
    if (m->getId() == userId) {
      m->setAccountStatus(domain::AccountStatus::Active);
      m->setActive(true);
      m->getAccount().violationCount = 0;
      found = true;
    }
    view.push_back(m.get());
  }
  if (!found) {
    throw lms::exceptions::MemberNotFoundException(userId);
  }
  repository_.saveAll(view);
}

bool UserService::resetPassword(int userId,
                                const std::string& newPassword) {
  guard_.require(security::Permission::ResetPassword);
  return authService_.resetPassword(userId, newPassword);
}

std::vector<std::unique_ptr<domain::Member>> UserService::allUsers() const {
  guard_.require(security::Permission::ViewMembers);
  return repository_.loadAll();
}

}  // namespace lms::services