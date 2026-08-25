#include "Admin.hpp"

Admin::Admin() : Member(), adminCredentials() {
   setRole("Admin");
}

Admin::Admin(int id, const std::string &name)
    : Member(id, name, "Admin"), adminCredentials() {}

Admin::Admin(int id, const std::string &name, const std::string &username,
             const std::string &passwordHash, bool active,
             std::time_t createdAt, std::time_t updatedAt)
    : Member(id, name, "Admin"), adminCredentials() {
   (void)username;
   (void)passwordHash;
   (void)active;
   (void)createdAt;
   (void)updatedAt;
}
