#include "domain/users/Member.hpp"

#include <utility>

namespace lms::domain {

Member::Member(int id, std::string name)
    : id_(id), name_(std::move(name)), role_("Member") {}

Member::Member(int id, std::string name, std::string role)
    : id_(id), name_(std::move(name)), role_(std::move(role)) {}

}  // namespace lms::domain