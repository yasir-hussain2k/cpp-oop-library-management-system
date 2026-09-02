#include "Library.hpp"
#include "domain/items/Book.hpp"
#include "domain/users/Admin.hpp"
#include "domain/users/Librarian.hpp"
#include "domain/users/Student.hpp"
#include "persistence/BillingRepository.hpp"
#include "persistence/BookRepository.hpp"
#include "persistence/LoanRepository.hpp"
#include "persistence/MemberRepository.hpp"
#include "persistence/RequestRepository.hpp"
#include "security/AuthorizationGuard.hpp"
#include "security/PasswordHasher.hpp"
#include "services/AuthService.hpp"
#include "services/CatalogService.hpp"
#include "services/CirculationService.hpp"
#include "services/FineService.hpp"
#include "services/SessionContext.hpp"
#include "services/UserService.hpp"
#include "ui/MenuManager.hpp"
#include "utils.hpp"

#include <ctime>
#include <filesystem>
#include <iostream>
#include <memory>

int main() {
  using namespace lms;

  // Ensure the data directory exists before any repository tries to write.
  std::error_code ec;
  std::filesystem::create_directories("data", ec);

  // ---- Persistence wiring ------------------------------------------------
  persistence::BookRepository bookRepo("data/books.csv");
  persistence::MemberRepository memberRepo("data/members.csv");
  persistence::LoanRepository loanRepo("data/loans.csv");
  persistence::RequestRepository requestRepo("data/requests.csv");
  persistence::BillingRepository billingRepo("data/billing.csv");

  // ---- In-memory state ---------------------------------------------------
  Library library;
  for (auto& item : bookRepo.loadAll()) {
    library.addItem(std::move(item));
  }
  for (auto& member : memberRepo.loadAll()) {
    library.addMember(std::move(member));
  }

  // ---- Seed default admin if the repository is empty --------------------
  if (library.members().empty()) {
    security::PasswordHasher hasher;
    auto admin = std::make_unique<domain::Admin>(1, "Default Admin");
    auto hashed = hasher.hashWithNewSalt("admin123");
    admin->getAccount().username = "admin";
    admin->getAccount().passwordHash = hashed.hash;
    admin->getAccount().salt = hashed.salt;
    admin->getAccount().createdAt = std::time(nullptr);
    admin->getAccount().updatedAt = std::time(nullptr);
    const domain::Admin* raw = admin.get();
    memberRepo.add(*raw);
    library.addMember(std::move(admin));
    std::cout << "Seeded default admin (username=admin, password=admin123).\n";
  }

  // ---- Services ----------------------------------------------------------
  services::SessionContext session;
  security::PasswordHasher hasher;
  security::AuthorizationGuard guard(session);
  services::AuthService auth(memberRepo, hasher, session);
  services::CatalogService catalog(library, guard);
  services::FineService fines(library, memberRepo, billingRepo, guard);
  services::CirculationService circulation(library, loanRepo, requestRepo,
                                           fines, guard);
  services::UserService users(memberRepo, auth, guard);

  // ---- UI ----------------------------------------------------------------
  lms::ui::MenuManager menu(library, session, auth, catalog, circulation,
                            fines, users);
  return menu.run();
}