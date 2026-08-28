#include "domain/users/Librarian.hpp"

#include <utility>

namespace lms::domain {

Librarian::Librarian() : Member() { setRole("Librarian"); }

Librarian::Librarian(int id, const std::string& name)
    : Member(id, name, "Librarian") {}

Librarian::Librarian(int id, const std::string& name,
                     const std::string& username,
                     const std::string& passwordHash, bool active,
                     std::time_t createdAt, std::time_t updatedAt)
    : Member(id, name, "Librarian") {
  account_.username = username;
  account_.passwordHash = passwordHash;
  account_.active = active;
  account_.createdAt = createdAt;
  account_.updatedAt = updatedAt;
}

}  // namespace lms::domain