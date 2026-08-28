#ifndef LMS_PERSISTENCE_BOOK_REPOSITORY_HPP
#define LMS_PERSISTENCE_BOOK_REPOSITORY_HPP

#include "domain/items/Book.hpp"
#include "domain/items/LibraryItem.hpp"
#include "domain/items/Magazine.hpp"
#include "domain/items/ResearchPaper.hpp"

#include <memory>
#include <string>
#include <vector>

namespace lms::persistence {

/**
 * Persistence for `LibraryItem`.  Each row carries an explicit type tag
 * (column 0) so polymorphic deserialisation works without separate files
 * per concrete type.
 */
class BookRepository {
 public:
  explicit BookRepository(std::string path);

  std::vector<std::unique_ptr<domain::LibraryItem>> loadAll();
  void saveAll(const std::vector<const domain::LibraryItem*>& items);
  void add(const domain::LibraryItem& item);

  const std::string& getPath() const noexcept { return path_; }

 private:
  std::string path_;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_BOOK_REPOSITORY_HPP