#include "ui/MenuManager.hpp"

#include "domain/items/Book.hpp"
#include "domain/users/Account.hpp"
#include "exceptions/LibraryException.hpp"
#include "security/Permission.hpp"
#include "security/RolePermissions.hpp"
#include "utils/InputValidator.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>

namespace lms::ui {

namespace {

void clearScreen() {
#ifdef _WIN32
  std::system("cls");
#else
  std::system("clear");
#endif
}

bool has(const services::SessionContext& s, security::Permission p) {
  return s.isAuthenticated() &&
         security::RolePermissions::roleHas(s.currentRole(), p);
}

}  // namespace

MenuManager::MenuManager(Library& library, services::SessionContext& session,
                         services::AuthService& auth,
                         services::CatalogService& catalog,
                         services::CirculationService& circulation,
                         services::FineService& fines,
                         services::UserService& users)
    : library_(library),
      session_(session),
      auth_(auth),
      catalog_(catalog),
      circulation_(circulation),
      fines_(fines),
      users_(users) {}

void MenuManager::showMainMenu(std::ostream& out) const {
  out << "\n=== Library Management System ===\n";
  if (session_.isAuthenticated()) {
    out << "Logged in as: " << session_.currentRole() << " (#"
        << session_.currentUserId() << ")\n";
  } else {
    out << "Not logged in\n";
  }
  out << "1.  List items\n";
  out << "2.  Search catalog\n";
  if (!session_.isAuthenticated()) {
    out << "3.  Login\n";
    out << "4.  Register\n";
  } else {
    if (has(session_, security::Permission::AddBook))    out << "3.  Add book\n";
    if (has(session_, security::Permission::RemoveBook)) out << "4.  Remove book\n";
    if (has(session_, security::Permission::IssueBook))  out << "5.  Issue book\n";
    if (has(session_, security::Permission::ReturnBook)) out << "6.  Return book\n";
    out << "7.  My loans\n";
    out << "8.  Pay fine\n";
    if (has(session_, security::Permission::ViewMembers)) out << "9.  List members\n";
    if (has(session_, security::Permission::ManageUsers)) out << "10. User management\n";
    out << "11. Change password\n";
    out << "0.  Logout\n";
  }
  out << "-1. Quit application\n";
}

int MenuManager::readChoice(std::istream& in, std::ostream& out) const {
  return utils::InputValidator::getIntInRange(in, out, "Choice: ", -1, 50);
}

void MenuManager::listItems(std::ostream& out) const {
  for (const auto* item : catalog_.listAll()) {
    out << item->getId() << ": " << item->getTitle() << " ("
        << item->typeName() << ") "
        << (item->isAvailable() ? "[Available]" : "[Issued]") << "\n";
  }
}

void MenuManager::searchItems(std::istream& in, std::ostream& out) const {
  const std::string title =
      utils::InputValidator::getNonEmptyLine(in, out, "Title fragment: ");
  for (const auto* item : catalog_.searchByTitle(title)) {
    out << item->getId() << ": " << item->getTitle() << "\n";
  }
}

void MenuManager::addItemFlow(std::istream& in, std::ostream& out) {
  try {
    const int id = utils::InputValidator::getIntInRange(
        in, out, "Book ID: ", 1, 1000000);
    const std::string title =
        utils::InputValidator::getNonEmptyLine(in, out, "Title: ");
    const std::string author =
        utils::InputValidator::getNonEmptyLine(in, out, "Author: ");
    const int copies = utils::InputValidator::getIntInRange(
        in, out, "Total copies: ", 1, 1000000);
    catalog_.addBook(domain::Book(id, title, author, "", 0, "", copies));
    out << "Book added.\n";
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Error: " << e.what() << "\n";
  }
}

void MenuManager::removeItemFlow(std::istream& in, std::ostream& out) {
  const int id =
      utils::InputValidator::getIntInRange(in, out, "Book ID: ", 1, 1000000);
  if (catalog_.removeBook(id)) {
    out << "Book removed.\n";
  } else {
    out << "No such book.\n";
  }
}

void MenuManager::issueItemFlow(std::istream& in, std::ostream& out) {
  const int itemId =
      utils::InputValidator::getIntInRange(in, out, "Item ID: ", 1, 1000000);
  const int userId = utils::InputValidator::getIntInRange(
      in, out, "Member ID: ", 1, 1000000);
  try {
    auto loan = circulation_.checkoutItem(userId, itemId, std::time(nullptr));
    out << "Checked out, loan id " << loan.loanId << ".\n";
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Cannot issue: " << e.what() << "\n";
  }
}

void MenuManager::returnItemFlow(std::istream& in, std::ostream& out) {
  const int loanId =
      utils::InputValidator::getIntInRange(in, out, "Loan ID: ", 1, 1000000);
  try {
    auto loan = circulation_.returnItem(loanId, std::time(nullptr));
    out << "Returned. Status: "
        << (loan.status == domain::LoanStatus::Overdue ? "Overdue"
                                                        : "Returned")
        << "\n";
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Cannot return: " << e.what() << "\n";
  }
}

void MenuManager::myLoans(std::ostream& out) const {
  for (const auto& loan : circulation_.activeLoansFor(session_.currentUserId())) {
    out << "Loan " << loan.loanId << " item " << loan.itemId
        << " due " << loan.dueDate << "\n";
  }
}

void MenuManager::payFineFlow(std::istream& in, std::ostream& out) {
  const int userId = session_.currentUserId();
  try {
    out << "Balance: " << fines_.getBalance(userId) << "\n";
    const double amount = utils::InputValidator::getIntInRange(
        in, out, "Pay amount (whole units): ", 0, 1000000);
    fines_.payFine(userId, static_cast<double>(amount));
    out << "Payment accepted.\n";
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Payment failed: " << e.what() << "\n";
  }
}

void MenuManager::listMembers(std::ostream& out) const {
  for (const auto& m : library_.members()) {
    out << m->getId() << ": " << m->getName() << " (" << m->getRole() << ")\n";
  }
}

void MenuManager::userManagementFlow(std::istream& in, std::ostream& out) {
  out << "1. List users  2. Create user  3. Suspend  4. Activate  5. Reset pw\n";
  const int ch = utils::InputValidator::getIntInRange(in, out, "Sub-choice: ",
                                                       1, 5);
  if (ch == 1) {
    for (const auto* m : users_.allUsers()) {
      out << m->getId() << ": " << m->getUsername() << " (" << m->getRole()
          << ")\n";
    }
  } else if (ch == 2) {
    registerFlow(in, out);
  } else if (ch == 3) {
    const int id = utils::InputValidator::getIntInRange(in, out, "User id: ",
                                                        1, 1000000);
    users_.suspend(id);
    out << "Suspended.\n";
  } else if (ch == 4) {
    const int id = utils::InputValidator::getIntInRange(in, out, "User id: ",
                                                        1, 1000000);
    users_.activate(id);
    out << "Activated.\n";
  } else if (ch == 5) {
    const int id = utils::InputValidator::getIntInRange(in, out, "User id: ",
                                                        1, 1000000);
    const std::string pw = utils::InputValidator::getPassword(
        in, out, "New password: ");
    if (users_.resetPassword(id, pw)) out << "Password reset.\n";
  }
}

void MenuManager::loginFlow(std::istream& in, std::ostream& out) {
  const std::string username =
      utils::InputValidator::getNonEmptyLine(in, out, "Username: ");
  const std::string password =
      utils::InputValidator::getPassword(in, out, "Password: ");
  if (auth_.login(username, password, std::time(nullptr))) {
    out << "Welcome, " << session_.currentRole() << "!\n";
  } else {
    out << "Invalid credentials or inactive account.\n";
  }
}

void MenuManager::logoutFlow() {
  auth_.logout();
  std::cout << "Logged out.\n";
}

void MenuManager::registerFlow(std::istream& in, std::ostream& out) {
  const std::string role = utils::InputValidator::getNonEmptyLine(
      in, out, "Role (Student/Faculty/Librarian/Admin): ");
  const int id =
      utils::InputValidator::getIntInRange(in, out, "Numeric id: ", 1, 1000000);
  const std::string name =
      utils::InputValidator::getNonEmptyLine(in, out, "Full name: ");
  const std::string username =
      utils::InputValidator::getNonEmptyLine(in, out, "Username: ");
  const std::string password =
      utils::InputValidator::getPassword(in, out, "Password: ");
  try {
    if (session_.isAuthenticated() &&
        has(session_, security::Permission::ManageUsers)) {
      users_.createUser(role, id, name, username, password, std::time(nullptr));
    } else {
      auth_.registerUser(role, id, name, username, password,
                         std::time(nullptr));
    }
    out << "Account created.\n";
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Registration failed: " << e.what() << "\n";
  }
}

void MenuManager::changePasswordFlow(std::istream& in, std::ostream& out) {
  const std::string oldPw =
      utils::InputValidator::getPassword(in, out, "Current password: ");
  const std::string newPw =
      utils::InputValidator::getPassword(in, out, "New password: ");
  if (auth_.changeOwnPassword(oldPw, newPw)) {
    out << "Password changed.\n";
  } else {
    out << "Old password incorrect.\n";
  }
}

void MenuManager::dispatch(std::istream& in, std::ostream& out, int choice) {
  if (choice == -1) {
    throw std::runtime_error("quit");
  }
  if (choice == 1) { listItems(out); return; }
  if (choice == 2) { searchItems(in, out); return; }
  if (!session_.isAuthenticated()) {
    if (choice == 3) { loginFlow(in, out); return; }
    if (choice == 4) { registerFlow(in, out); return; }
    return;
  }
  switch (choice) {
    case 3:  addItemFlow(in, out); break;
    case 4:  removeItemFlow(in, out); break;
    case 5:  issueItemFlow(in, out); break;
    case 6:  returnItemFlow(in, out); break;
    case 7:  myLoans(out); break;
    case 8:  payFineFlow(in, out); break;
    case 9:  listMembers(out); break;
    case 10: userManagementFlow(in, out); break;
    case 11: changePasswordFlow(in, out); break;
    case 0:  logoutFlow(); break;
    default: out << "Unknown choice.\n";
  }
}

int MenuManager::run() {
  std::istream& in = std::cin;
  std::ostream& out = std::cout;
  while (true) {
    clearScreen();
    showMainMenu(out);
    const int choice = readChoice(in, out);
    try {
      dispatch(in, out, choice);
    } catch (const std::runtime_error& e) {
      if (std::string(e.what()) == "quit") {
        return 0;
      }
      out << "Error: " << e.what() << "\n";
    } catch (const lms::exceptions::LibraryException& e) {
      out << "Error: " << e.what() << "\n";
    }
    out << "\nPress Enter to continue...";
    in.get();
  }
}

}  // namespace lms::ui