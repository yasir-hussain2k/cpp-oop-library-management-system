#include "services/CatalogService.hpp"

#include "domain/items/Book.hpp"

#include <algorithm>
#include <cctype>

namespace lms::services {

namespace {

std::string toLower(const std::string& s) {
  std::string out;
  out.reserve(s.size());
  for (char c : s) {
    out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
  }
  return out;
}

bool containsCI(const std::string& haystack, const std::string& needle) {
  if (needle.empty()) {
    return true;
  }
  const auto h = toLower(haystack);
  const auto n = toLower(needle);
  return h.find(n) != std::string::npos;
}

}  // namespace

CatalogService::CatalogService(Library& library,
                               security::AuthorizationGuard& guard)
    : library_(library), guard_(guard) {}

std::vector<const domain::LibraryItem*> CatalogService::listAll() {
  std::vector<const domain::LibraryItem*> out;
  out.reserve(library_.items().size());
  for (const auto& item : library_.items()) {
    out.push_back(item.get());
  }
  return out;
}

std::vector<const domain::LibraryItem*> CatalogService::searchByTitle(
    const std::string& partial) {
  std::vector<const domain::LibraryItem*> out;
  for (const auto& item : library_.items()) {
    if (containsCI(item->getTitle(), partial)) {
      out.push_back(item.get());
    }
  }
  return out;
}

std::vector<const domain::LibraryItem*> CatalogService::searchByAuthor(
    const std::string& partial) {
  std::vector<const domain::LibraryItem*> out;
  for (const auto& item : library_.items()) {
    if (auto* book = dynamic_cast<const domain::Book*>(item.get())) {
      if (containsCI(book->getAuthor(), partial)) {
        out.push_back(item.get());
      }
    }
  }
  return out;
}

std::optional<const domain::LibraryItem*> CatalogService::findById(int id) {
  auto raw = library_.findItem(id);
  if (!raw.has_value()) {
    return std::nullopt;
  }
  return raw.value();
}

std::vector<const domain::LibraryItem*> CatalogService::filterByGenre(
    const std::string& genre) {
  std::vector<const domain::LibraryItem*> out;
  for (const auto& item : library_.items()) {
    if (auto* book = dynamic_cast<const domain::Book*>(item.get())) {
      if (containsCI(book->getGenre(), genre)) {
        out.push_back(item.get());
      }
    }
  }
  return out;
}

std::vector<const domain::LibraryItem*> CatalogService::filterByAvailability(
    bool availableOnly) {
  std::vector<const domain::LibraryItem*> out;
  for (const auto& item : library_.items()) {
    if (item->isAvailable() == availableOnly) {
      out.push_back(item.get());
    }
  }
  return out;
}

void CatalogService::addBook(const domain::Book& book) {
  guard_.require(security::Permission::AddBook);
  library_.addBook(book);
}

bool CatalogService::removeBook(int id) {
  guard_.require(security::Permission::RemoveBook);
  return library_.removeItem(id);
}

}  // namespace lms::services