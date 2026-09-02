#include "Library.hpp"
#include "domain/items/Book.hpp"
#include "domain/users/Admin.hpp"
#include "exceptions/LibraryException.hpp"
#include "security/AuthorizationGuard.hpp"
#include "services/CatalogService.hpp"
#include "services/SessionContext.hpp"
#include "gtest/gtest.h"

using lms::domain::Admin;
using lms::domain::Book;
using lms::security::AuthorizationGuard;
using lms::services::CatalogService;
using lms::services::SessionContext;

TEST(CatalogServiceTest, SearchByTitleSubstring) {
  Library lib;
  lib.addItem(std::make_unique<Book>(1, "C++ Primer", "Lippman"));
  lib.addItem(std::make_unique<Book>(2, "Effective C++", "Meyers"));
  lib.addItem(std::make_unique<Book>(3, "Clean Code", "Martin"));

  SessionContext session;
  AuthorizationGuard guard(session);
  CatalogService catalog(lib, guard);
  session.login(std::make_shared<Admin>(1, "A"), 0);

  auto hits = catalog.searchByTitle("C++");
  EXPECT_EQ(hits.size(), 2u);
}

TEST(CatalogServiceTest, FilterByAvailability) {
  Library lib;
  auto a = std::make_unique<Book>(1, "A", "X");
  auto b = std::make_unique<Book>(2, "B", "X");
  a->issueBook();
  lib.addItem(std::move(a));
  lib.addItem(std::move(b));

  SessionContext session;
  AuthorizationGuard guard(session);
  CatalogService catalog(lib, guard);
  session.login(std::make_shared<Admin>(1, "A"), 0);

  auto available = catalog.filterByAvailability(true);
  EXPECT_EQ(available.size(), 1u);
  EXPECT_EQ(available[0]->getId(), 2);
}

TEST(CatalogServiceTest, AddBookRequiresPermission) {
  Library lib;
  SessionContext session;
  AuthorizationGuard guard(session);
  CatalogService catalog(lib, guard);

  EXPECT_THROW(catalog.addBook(Book(1, "T", "A")),
               lms::exceptions::UnauthorizedAccessException);
}
