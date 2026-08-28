#ifndef LMS_SERVICES_CATALOG_SERVICE_HPP
#define LMS_SERVICES_CATALOG_SERVICE_HPP

#include "Library.hpp"
#include "domain/items/LibraryItem.hpp"
#include "security/AuthorizationGuard.hpp"

#include <optional>
#include <string>
#include <vector>

namespace lms::services {

/**
 * Catalog browsing / searching service.  All RBAC-gated lookups funnel
 * through this class so the UI never has to reach into the raw `Library`.
 */
class CatalogService {
 public:
  CatalogService(Library& library, security::AuthorizationGuard& guard);

  /** Returns every item in insertion order. */
  std::vector<const domain::LibraryItem*> listAll();

  /** Case-insensitive substring search on title. */
  std::vector<const domain::LibraryItem*> searchByTitle(
      const std::string& partial);

  /** Case-insensitive substring search on author (Book only). */
  std::vector<const domain::LibraryItem*> searchByAuthor(
      const std::string& partial);

  /** Exact match on id (or ISBN-like id). */
  std::optional<const domain::LibraryItem*> findById(int id);

  std::vector<const domain::LibraryItem*> filterByGenre(
      const std::string& genre);
  std::vector<const domain::LibraryItem*> filterByAvailability(
      bool availableOnly);

  /** Adds a new book; the call is RBAC-gated to AddBook. */
  void addBook(const domain::Book& book);

  /** Removes a book; the call is RBAC-gated to RemoveBook. */
  bool removeBook(int id);

 private:
  Library& library_;
  security::AuthorizationGuard& guard_;
};

}  // namespace lms::services

#endif  // LMS_SERVICES_CATALOG_SERVICE_HPP