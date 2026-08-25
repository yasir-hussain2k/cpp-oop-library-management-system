#ifndef ADMIN_HPP
#define ADMIN_HPP

#include "Member.hpp"
#include <ctime>
#include <string>

class Admin : public Member {
private:
   [[maybe_unused]] std::string adminCredentials;

public:
   Admin();
   Admin(int id, const std::string &name);
   Admin(int id, const std::string &name, const std::string &username,
         const std::string &passwordHash, bool active,
         std::time_t createdAt, std::time_t updatedAt);
};

#endif
