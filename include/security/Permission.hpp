#ifndef LMS_SECURITY_PERMISSION_HPP
#define LMS_SECURITY_PERMISSION_HPP

#include <string>

namespace lms::security {

/**
 * Strongly-typed enumeration of every privileged action the application
 * understands.  UI / services check permissions by name against the role
 * matrix in `RolePermissions.hpp`.
 */
enum class Permission {
  AddBook,
  RemoveBook,
  UpdateBook,
  IssueBook,
  ReturnBook,
  ViewMembers,
  ManageUsers,
  ResetPassword,
  ViewReports,
  SearchCatalog,
  ReserveItem,
  RequestItem,
  ViewOwnBills,
  ApproveRequests,
  ViewBills,
};

const char* toString(Permission p);

}  // namespace lms::security

#endif  // LMS_SECURITY_PERMISSION_HPP