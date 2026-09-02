#include "security/RolePermissions.hpp"

#include <unordered_map>

namespace lms::security {

namespace {

const std::set<Permission> kUserPermissions = {};  // pending role: no access

const std::set<Permission> kStudentPermissions = {
    Permission::SearchCatalog,
    Permission::RequestItem,
    Permission::ViewOwnBills,
};

const std::set<Permission> kFacultyPermissions = {
    Permission::SearchCatalog,
    Permission::RequestItem,
    Permission::ViewOwnBills,
};

const std::set<Permission> kLibrarianPermissions = {
    Permission::AddBook,
    Permission::RemoveBook,
    Permission::UpdateBook,
    Permission::IssueBook,
    Permission::ReturnBook,
    Permission::ViewMembers,
    Permission::SearchCatalog,
    Permission::ApproveRequests,
    Permission::ViewBills,
};

const std::set<Permission> kAdminPermissions = {
    Permission::AddBook,
    Permission::RemoveBook,
    Permission::UpdateBook,
    Permission::IssueBook,
    Permission::ReturnBook,
    Permission::ViewMembers,
    Permission::ManageUsers,
    Permission::ResetPassword,
    Permission::ViewReports,
    Permission::SearchCatalog,
    Permission::ApproveRequests,
    Permission::ViewBills,
};

const std::set<Permission>& lookup(const std::string& role) {
  static const std::unordered_map<std::string, std::set<Permission>> kMap = {
      {"User",      kUserPermissions},
      {"Student",   kStudentPermissions},
      {"Faculty",   kFacultyPermissions},
      {"Librarian", kLibrarianPermissions},
      {"Admin",     kAdminPermissions},
  };
  static const std::set<Permission> kEmpty{};
  auto it = kMap.find(role);
  if (it == kMap.end()) {
    return kEmpty;
  }
  return it->second;
}

}  // namespace

const std::set<Permission>& RolePermissions::forRole(const std::string& role) {
  return lookup(role);
}

bool RolePermissions::roleHas(const std::string& role, Permission p) {
  return lookup(role).count(p) > 0;
}

}  // namespace lms::security