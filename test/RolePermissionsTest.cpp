#include "exceptions/LibraryException.hpp"
#include "security/AuthorizationGuard.hpp"
#include "security/Permission.hpp"
#include "security/RolePermissions.hpp"
#include "services/SessionContext.hpp"
#include "gtest/gtest.h"

using lms::security::AuthorizationGuard;
using lms::security::Permission;
using lms::security::RolePermissions;
using lms::services::SessionContext;

TEST(RolePermissionsTest, StudentCanSearch) {
  EXPECT_TRUE(RolePermissions::roleHas("Student", Permission::SearchCatalog));
  EXPECT_TRUE(RolePermissions::roleHas("Student", Permission::RequestItem));
  EXPECT_FALSE(RolePermissions::roleHas("Student", Permission::AddBook));
  EXPECT_FALSE(RolePermissions::roleHas("Student", Permission::ManageUsers));
}

TEST(RolePermissionsTest, LibrarianCanIssue) {
  EXPECT_TRUE(RolePermissions::roleHas("Librarian", Permission::IssueBook));
  EXPECT_TRUE(RolePermissions::roleHas("Librarian", Permission::ApproveRequests));
  EXPECT_TRUE(RolePermissions::roleHas("Librarian", Permission::ViewBills));
  EXPECT_FALSE(RolePermissions::roleHas("Librarian", Permission::ManageUsers));
}

TEST(RolePermissionsTest, AdminHasEverything) {
  for (auto p : {Permission::AddBook, Permission::ManageUsers,
                 Permission::ResetPassword, Permission::ViewReports,
                 Permission::ApproveRequests, Permission::ViewBills}) {
    EXPECT_TRUE(RolePermissions::roleHas("Admin", p));
  }
}

TEST(RolePermissionsTest, UserHasNoPermissions) {
  EXPECT_TRUE(RolePermissions::forRole("User").empty());
}

TEST(AuthorizationGuardTest, UnauthenticatedRequiresLogin) {
  SessionContext session;
  AuthorizationGuard guard(session);
  EXPECT_FALSE(guard.can(Permission::AddBook));
  EXPECT_THROW(guard.require(Permission::AddBook),
               lms::exceptions::UnauthorizedAccessException);
}