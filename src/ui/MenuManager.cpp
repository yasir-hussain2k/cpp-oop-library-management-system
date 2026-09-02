#include "ui/MenuManager.hpp"

#include "domain/billing/BillingRecord.hpp"
#include "domain/items/Book.hpp"
#include "domain/requests/IssueRequest.hpp"
#include "domain/users/Account.hpp"
#include "exceptions/LibraryException.hpp"
#include "security/Permission.hpp"
#include "security/RolePermissions.hpp"
#include "utils/InputValidator.hpp"

#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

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

std::string formatTime(std::time_t t) {
  std::tm tm{};
#ifdef _WIN32
  localtime_s(&tm, &t);
#else
  localtime_r(&t, &tm);
#endif
  std::ostringstream ss;
  ss << std::put_time(&tm, "%Y-%m-%d");
  return ss.str();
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
    out << "Logged in as: " << session_.currentUser()->getName() << " ("
        << session_.currentRole() << ")\n";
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
    if (has(session_, security::Permission::RequestItem)) out << "5.  Request issued book\n";
    out << "6.  My active loans\n";
    if (has(session_, security::Permission::RequestItem)) out << "7.  My issue requests\n";
    if (has(session_, security::Permission::ViewOwnBills)) out << "8.  My statement\n";
    out << "9.  Pay fine\n";
    if (has(session_, security::Permission::ApproveRequests)) out << "10. Pending requests\n";
    if (has(session_, security::Permission::IssueBook))     out << "11. Issue book\n";
    if (has(session_, security::Permission::ReturnBook))    out << "12. Return book\n";
    if (has(session_, security::Permission::ViewBills))     out << "13. All loans\n";
    if (has(session_, security::Permission::ViewBills))     out << "14. All statements\n";
    if (has(session_, security::Permission::ViewMembers))   out << "15. List members\n";
    if (has(session_, security::Permission::ManageUsers))   out << "16. User management\n";
    out << "17. Change password\n";
    out << "0.  Logout\n";
  }
  out << "-1. Quit application\n";
}

int MenuManager::readChoice(std::istream& in, std::ostream& out) const {
  return utils::InputValidator::getIntInRange(in, out, "Choice: ", -1, 30);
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

void MenuManager::requestIssueFlow(std::istream& in, std::ostream& out) {
  const int userId = session_.currentUserId();
  const int itemId =
      utils::InputValidator::getIntInRange(in, out, "Item ID: ", 1, 1000000);
  try {
    auto req = circulation_.requestIssue(userId, itemId, std::time(nullptr));
    out << "Request #" << req.requestId << " submitted. Awaiting Librarian "
        << "approval.\n";
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Cannot request: " << e.what() << "\n";
  }
}

void MenuManager::myLoans(std::ostream& out) const {
  const int userId = session_.currentUserId();
  const auto loans = circulation_.activeLoansFor(userId);
  if (loans.empty()) {
    out << "No active loans.\n";
    return;
  }
  for (const auto& loan : loans) {
    std::string title = "item #" + std::to_string(loan.itemId);
    if (auto item = library_.findItem(loan.itemId)) {
      title = item.value()->getTitle();
    }
    out << "Loan " << loan.loanId << " \"" << title << "\" issued "
        << formatTime(loan.checkoutDate) << " valid till "
        << formatTime(loan.dueDate) << "\n";
  }
}

void MenuManager::myRequests(std::ostream& out) const {
  const int userId = session_.currentUserId();
  const auto requests = circulation_.requestsFor(userId);
  if (requests.empty()) {
    out << "No requests.\n";
    return;
  }
  for (const auto& r : requests) {
    std::string title = "item #" + std::to_string(r.itemId);
    if (auto item = library_.findItem(r.itemId)) {
      title = item.value()->getTitle();
    }
    const char* status = r.status == domain::RequestStatus::Pending
                             ? "Pending"
                             : r.status == domain::RequestStatus::Approved
                                   ? "Approved"
                                   : "Rejected";
    out << "Request #" << r.requestId << " \"" << title << "\" " << status
        << " (submitted " << formatTime(r.requestDate) << ")";
    if (r.status == domain::RequestStatus::Rejected && !r.note.empty()) {
      out << " — " << r.note;
    }
    out << "\n";
  }
}

void MenuManager::myStatement(std::ostream& out) const {
  const services::Statement stmt = fines_.statementFor(session_.currentUserId());
  out << stmt.memberName << " — balance due: " << stmt.due << "\n";
  out << "  Total charged: " << stmt.totalCharged
      << "  Total paid: " << stmt.totalPaid
      << "  Total penalties: " << stmt.totalPenalties << "\n";
  for (const auto& r : stmt.records) {
    const char* type = r.type == domain::BillingType::Charge
                           ? "Charge"
                           : r.type == domain::BillingType::Penalty
                                 ? "Penalty"
                                 : "Payment";
    out << "  [" << formatTime(r.date) << "] " << type << " " << r.amount
        << " — " << r.description << "\n";
  }
}

void MenuManager::payFineFlow(std::istream& in, std::ostream& out) {
  const int userId = session_.currentUserId();
  try {
    out << "Balance: " << fines_.getBalance(userId) << "\n";
    const double amount = utils::InputValidator::getIntInRange(
        in, out, "Pay amount (whole units): ", 0, 1000000000);
    fines_.payFine(userId, amount);
    out << "Payment accepted. New balance: " << fines_.getBalance(userId)
        << "\n";
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Payment failed: " << e.what() << "\n";
  }
}

void MenuManager::pendingRequestsFlow(std::istream& in, std::ostream& out) {
  const auto pending = circulation_.pendingRequests();
  if (pending.empty()) {
    out << "No pending requests.\n";
    return;
  }
  for (const auto& r : pending) {
    std::string memberName = "#" + std::to_string(r.memberId);
    std::string title = "#" + std::to_string(r.itemId);
    if (auto m = library_.findMember(r.memberId)) memberName = m.value()->getName();
    if (auto item = library_.findItem(r.itemId)) title = item.value()->getTitle();
    const auto* item = library_.findItem(r.itemId).value_or(nullptr);
    out << "Req #" << r.requestId << " " << memberName << " wants \""
        << title << "\""
        << (item && item->isAvailable() ? " [stock available]"
                                        : " [no stock]")
        << " (submitted " << formatTime(r.requestDate) << ")\n";
  }
  out << "\n1. Approve\n2. Reject\n0. Back\n";
  const int ch =
      utils::InputValidator::getIntInRange(in, out, "Choice: ", 0, 2);
  if (ch == 0) return;
  const int id =
      utils::InputValidator::getIntInRange(in, out, "Request id: ", 1, 1000000);
  try {
    if (ch == 1) {
      circulation_.approveRequest(id, std::time(nullptr));
      out << "Request approved, book issued.\n";
    } else {
      const std::string note =
          utils::InputValidator::getLine(in, out, "Rejection note: ");
      circulation_.rejectRequest(id, note);
      out << "Request rejected.\n";
    }
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Cannot process: " << e.what() << "\n";
  }
}

void MenuManager::issueItemFlow(std::istream& in, std::ostream& out) {
  const int itemId =
      utils::InputValidator::getIntInRange(in, out, "Item ID: ", 1, 1000000);
  const int userId = utils::InputValidator::getIntInRange(
      in, out, "Member ID: ", 1, 1000000);
  try {
    auto loan = circulation_.checkoutItem(userId, itemId, std::time(nullptr));
    out << "Checked out, loan id " << loan.loanId << " (valid till "
        << formatTime(loan.dueDate) << ").\n";
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Cannot issue: " << e.what() << "\n";
  }
}

void MenuManager::returnItemFlow(std::istream& in, std::ostream& out) {
  const int loanId =
      utils::InputValidator::getIntInRange(in, out, "Loan ID: ", 1, 1000000);
  try {
    auto loan = circulation_.returnItem(loanId, std::time(nullptr));
    if (loan.status == domain::LoanStatus::Overdue) {
      out << "Returned late. Penalty charged.\n";
    } else {
      out << "Returned on time.\n";
    }
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Cannot return: " << e.what() << "\n";
  }
}

void MenuManager::listAllLoans(std::ostream& out) const {
  const auto loans = circulation_.allLoans();
  if (loans.empty()) {
    out << "No loans recorded.\n";
    return;
  }
  for (const auto& loan : loans) {
    out << "Loan " << loan.loanId << " member " << loan.memberId << " item "
        << loan.itemId << " issued " << formatTime(loan.checkoutDate)
        << " due " << formatTime(loan.dueDate) << " status "
        << (loan.status == domain::LoanStatus::Active     ? "Active"
            : loan.status == domain::LoanStatus::Returned ? "Returned"
                                                          : "Overdue")
        << "\n";
  }
}

void MenuManager::listAllStatements(std::ostream& out) const {
  const auto statements = fines_.allStatements();
  if (statements.empty()) {
    out << "No outstanding balances.\n";
    return;
  }
  for (const auto& stmt : statements) {
    out << stmt.memberName << " (#" << stmt.memberId
        << ") — due " << stmt.due << "\n";
    for (const auto& r : stmt.records) {
      const char* type = r.type == domain::BillingType::Charge
                             ? "Charge"
                             : r.type == domain::BillingType::Penalty
                                   ? "Penalty"
                                   : "Payment";
      out << "    [" << formatTime(r.date) << "] " << type << " " << r.amount
          << " — " << r.description << "\n";
    }
  }
}

void MenuManager::listMembers(std::ostream& out) const {
  for (const auto& m : library_.members()) {
    out << m->getId() << ": " << m->getName() << " (" << m->getRole()
        << ") " << (m->isActive() ? "active" : "inactive");
    if (m->getAccount().violationCount > 0) {
      out << " violations=" << m->getAccount().violationCount;
    }
    out << "\n";
  }
}

void MenuManager::userManagementFlow(std::istream& in, std::ostream& out) {
  out << "1. List users\n";
  out << "2. Create user (with role)\n";
  out << "3. Assign role to pending user\n";
  out << "4. Delete user\n";
  out << "5. Suspend\n";
  out << "6. Activate\n";
  out << "7. Ban\n";
  out << "8. Unban\n";
  out << "9. Reset password\n";
  out << "0. Back\n";
  const int ch =
      utils::InputValidator::getIntInRange(in, out, "Sub-choice: ", 0, 9);
  if (ch == 0) return;
  const int id = utils::InputValidator::getIntInRange(
      in, out, "User id: ", 1, 1000000);
  try {
    switch (ch) {
      case 1:
        for (const auto& m : users_.allUsers()) {
          out << m->getId() << ": " << m->getUsername() << " (" << m->getRole()
              << ") " << (m->isActive() ? "active" : "inactive") << "\n";
        }
        return;
      case 2: {
        const std::string role = utils::InputValidator::getNonEmptyLine(
            in, out, "Role (Student/Faculty/Librarian/Admin): ");
        const std::string name =
            utils::InputValidator::getNonEmptyLine(in, out, "Full name: ");
        const std::string username =
            utils::InputValidator::getNonEmptyLine(in, out, "Username: ");
        const std::string password =
            utils::InputValidator::getPassword(in, out, "Password: ");
        users_.createUser(role, name, username, password, std::time(nullptr));
        out << "Account created.\n";
        return;
      }
      case 3: {
        const std::string role = utils::InputValidator::getNonEmptyLine(
            in, out, "Assign role (Student/Faculty/Librarian): ");
        users_.assignRole(id, role);
        out << "Role assigned.\n";
        return;
      }
      case 4: users_.deleteUser(id); out << "User deleted.\n"; return;
      case 5: users_.suspend(id); out << "Suspended.\n"; return;
      case 6: users_.activate(id); out << "Activated.\n"; return;
      case 7: users_.ban(id); out << "Banned.\n"; return;
      case 8: users_.unban(id); out << "Unbanned.\n"; return;
      case 9: {
        const std::string pw =
            utils::InputValidator::getPassword(in, out, "New password: ");
        if (users_.resetPassword(id, pw)) out << "Password reset.\n";
        return;
      }
      default: return;
    }
  } catch (const lms::exceptions::LibraryException& e) {
    out << "Error: " << e.what() << "\n";
  }
}

void MenuManager::loginFlow(std::istream& in, std::ostream& out) {
  const std::string username =
      utils::InputValidator::getNonEmptyLine(in, out, "Username: ");
  const std::string password =
      utils::InputValidator::getPassword(in, out, "Password: ");
  switch (auth_.login(username, password, std::time(nullptr))) {
    case services::LoginResult::Success:
      out << "Welcome, " << session_.currentRole() << "!\n";
      break;
    case services::LoginResult::PendingApproval:
      out << "Your account is pending approval. Contact an admin to assign "
             "your role.\n";
      break;
    case services::LoginResult::InvalidCredentials:
      out << "Invalid credentials.\n";
      break;
    case services::LoginResult::AccountInactive:
      out << "Account inactive. Contact an admin.\n";
      break;
    case services::LoginResult::AccountBlocked:
      out << "Account blocked due to repeated violations. Contact an admin.\n";
      break;
  }
}

void MenuManager::logoutFlow() {
  auth_.logout();
  std::cout << "Logged out.\n";
}

void MenuManager::registerFlow(std::istream& in, std::ostream& out) {
  if (session_.isAuthenticated() &&
      has(session_, security::Permission::ManageUsers)) {
    const std::string role = utils::InputValidator::getNonEmptyLine(
        in, out, "Role (Student/Faculty/Librarian/Admin): ");
    const std::string name =
        utils::InputValidator::getNonEmptyLine(in, out, "Full name: ");
    const std::string username =
        utils::InputValidator::getNonEmptyLine(in, out, "Username: ");
    const std::string password =
        utils::InputValidator::getPassword(in, out, "Password: ");
    try {
      users_.createUser(role, name, username, password, std::time(nullptr));
      out << "Account created with role " << role << ".\n";
    } catch (const lms::exceptions::LibraryException& e) {
      out << "Registration failed: " << e.what() << "\n";
    }
    return;
  }

  const std::string name =
      utils::InputValidator::getNonEmptyLine(in, out, "Full name: ");
  const std::string username =
      utils::InputValidator::getNonEmptyLine(in, out, "Username: ");
  const std::string password =
      utils::InputValidator::getPassword(in, out, "Password: ");
  try {
    const int id = auth_.registerUser(name, username, password,
                                      std::time(nullptr));
    out << "Account #" << id
        << " created. An admin must assign your role before you can log in.\n";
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
    case 3:  if (has(session_, security::Permission::AddBook)) { addItemFlow(in, out); } break;
    case 4:  if (has(session_, security::Permission::RemoveBook)) { removeItemFlow(in, out); } break;
    case 5:  requestIssueFlow(in, out); break;
    case 6:  myLoans(out); break;
    case 7:  myRequests(out); break;
    case 8:  myStatement(out); break;
    case 9:  payFineFlow(in, out); break;
    case 10: if (has(session_, security::Permission::ApproveRequests)) { pendingRequestsFlow(in, out); } break;
    case 11: if (has(session_, security::Permission::IssueBook)) { issueItemFlow(in, out); } break;
    case 12: if (has(session_, security::Permission::ReturnBook)) { returnItemFlow(in, out); } break;
    case 13: if (has(session_, security::Permission::ViewBills)) { listAllLoans(out); } break;
    case 14: if (has(session_, security::Permission::ViewBills)) { listAllStatements(out); } break;
    case 15: if (has(session_, security::Permission::ViewMembers)) { listMembers(out); } break;
    case 16: if (has(session_, security::Permission::ManageUsers)) { userManagementFlow(in, out); } break;
    case 17: changePasswordFlow(in, out); break;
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
    } catch (const lms::exceptions::LibraryException& e) {
      out << "Error: " << e.what() << "\n";
    } catch (const std::runtime_error& e) {
      if (std::string(e.what()) == "quit") {
        return 0;
      }
      out << "Error: " << e.what() << "\n";
    }
    out << "\nPress Enter to continue...";
    in.get();
  }
}

}  // namespace lms::ui