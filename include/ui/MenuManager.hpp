#ifndef LMS_UI_MENU_MANAGER_HPP
#define LMS_UI_MENU_MANAGER_HPP

#include "Library.hpp"
#include "services/AuthService.hpp"
#include "services/CatalogService.hpp"
#include "services/CirculationService.hpp"
#include "services/FineService.hpp"
#include "services/SessionContext.hpp"
#include "services/UserService.hpp"

#include <iosfwd>

namespace lms::ui {

/**
 * Role-aware menu router.  Builds the menu options dynamically based on
 * the active session's role + the permission matrix, then drives the
 * presentation loop until the user logs out.
 *
 * Unauthenticated visitors can only List / Search / Login / Register.
 * Registration always yields a pending `User` account; an Admin later
 * assigns Student/Faculty/Librarian via User Management.
 */
class MenuManager {
 public:
  MenuManager(Library& library, services::SessionContext& session,
              services::AuthService& auth,
              services::CatalogService& catalog,
              services::CirculationService& circulation,
              services::FineService& fines,
              services::UserService& users);

  int run();

 private:
  Library& library_;
  services::SessionContext& session_;
  services::AuthService& auth_;
  services::CatalogService& catalog_;
  services::CirculationService& circulation_;
  services::FineService& fines_;
  services::UserService& users_;

  void showMainMenu(std::ostream& out) const;
  int readChoice(std::istream& in, std::ostream& out) const;
  void dispatch(std::istream& in, std::ostream& out, int choice);

  void listItems(std::ostream& out) const;
  void searchItems(std::istream& in, std::ostream& out) const;
  void addItemFlow(std::istream& in, std::ostream& out);
  void removeItemFlow(std::istream& in, std::ostream& out);

  void requestIssueFlow(std::istream& in, std::ostream& out);
  void myLoans(std::ostream& out) const;
  void myRequests(std::ostream& out) const;
  void myStatement(std::ostream& out) const;
  void payFineFlow(std::istream& in, std::ostream& out);

  void pendingRequestsFlow(std::istream& in, std::ostream& out);
  void issueItemFlow(std::istream& in, std::ostream& out);
  void returnItemFlow(std::istream& in, std::ostream& out);
  void listAllLoans(std::ostream& out) const;
  void listAllStatements(std::ostream& out) const;
  void listMembers(std::ostream& out) const;

  void userManagementFlow(std::istream& in, std::ostream& out);
  void loginFlow(std::istream& in, std::ostream& out);
  void logoutFlow();
  void registerFlow(std::istream& in, std::ostream& out);
  void changePasswordFlow(std::istream& in, std::ostream& out);
};

}  // namespace lms::ui

#endif  // LMS_UI_MENU_MANAGER_HPP