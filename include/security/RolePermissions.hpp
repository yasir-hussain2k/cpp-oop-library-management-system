#ifndef LMS_SECURITY_ROLE_PERMISSIONS_HPP
#define LMS_SECURITY_ROLE_PERMISSIONS_HPP

#include "security/Permission.hpp"

#include <set>
#include <string>

namespace lms::security {

/**
 * Static role -> set<Permission> matrix.  The single source of truth for
 * RBAC decisions.
 */
class RolePermissions {
 public:
  static const std::set<Permission>& forRole(const std::string& role);

  static bool roleHas(const std::string& role, Permission p);
};

}  // namespace lms::security

#endif  // LMS_SECURITY_ROLE_PERMISSIONS_HPP