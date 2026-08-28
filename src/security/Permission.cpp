#include "security/Permission.hpp"

namespace lms::security {

const char* toString(Permission p) {
  switch (p) {
    case Permission::AddBook:       return "AddBook";
    case Permission::RemoveBook:    return "RemoveBook";
    case Permission::UpdateBook:    return "UpdateBook";
    case Permission::IssueBook:     return "IssueBook";
    case Permission::ReturnBook:    return "ReturnBook";
    case Permission::ViewMembers:   return "ViewMembers";
    case Permission::ManageUsers:   return "ManageUsers";
    case Permission::ResetPassword: return "ResetPassword";
    case Permission::ViewReports:   return "ViewReports";
    case Permission::SearchCatalog: return "SearchCatalog";
    case Permission::ReserveItem:   return "ReserveItem";
  }
  return "Unknown";
}

}  // namespace lms::security