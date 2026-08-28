#include "domain/users/Admin.hpp"

#include <utility>

namespace lms::domain {

Admin::Admin() : Member() { setRole("Admin"); }

Admin::Admin(int id, const std::string& name) : Member(id, name, "Admin") {}

Admin::Admin(int id, const std::string& name, const std::string& username,
             const std::string& passwordHash, bool active,
             std::time_t createdAt, std::time_t updatedAt)
    : Member(id, name, "Admin") {
  account_.username = username;
  account_.passwordHash = passwordHash;
  account_.active = active;
  account_.createdAt = createdAt;
  account_.updatedAt = updatedAt;
}

}  // namespace lms::domain