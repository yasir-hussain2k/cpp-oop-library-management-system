#include "Member.hpp"

Member::Member(int id, const std::string &name) : id(id), name(name) {}

int Member::getId() const {
  return id;
}
std::string Member::getName() const {
  return name;
}
