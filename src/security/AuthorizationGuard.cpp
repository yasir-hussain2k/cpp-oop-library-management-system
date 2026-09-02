#include "security/AuthorizationGuard.hpp"
#include "security/RolePermissions.hpp"

#include <exceptions/LibraryException.hpp>

namespace lms::security {

void AuthorizationGuard::require(Permission p) const {
  if (!can(p)) {
    throw lms::exceptions::UnauthorizedAccessException(toString(p));
  }
}

bool AuthorizationGuard::can(Permission p) const {
  if (!session_.isAuthenticated()) {
    return false;
  }
  return RolePermissions::roleHas(session_.currentRole(), p);
}

}  // namespace lms::security
