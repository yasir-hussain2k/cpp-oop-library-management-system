#include "Member.hpp"

Member::Member() : id(0), name(""), role("Member") {}

Member::Member(int id, const std::string &name)
   : id(id), name(name), role("Member") {}

Member::Member(int id, const std::string &name, const std::string &role)
   : id(id), name(name), role(role) {}

int Member::getId() const {
  return id;
}

std::string Member::getName() const {
  return name;
}

std::string Member::getRole() const {
  return role;
}

void Member::setRole(const std::string &newRole) {
  role = newRole;
}
