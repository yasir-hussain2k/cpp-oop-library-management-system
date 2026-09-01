#include "domain/users/User.hpp"

namespace lms::domain {

User::User() : Member() { setRole("User"); }

User::User(int id, const std::string& name) : Member(id, name, "User") {}

}  // namespace lms::domain