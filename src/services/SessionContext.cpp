#include "services/SessionContext.hpp"

#include <utility>

namespace lms::services {

void SessionContext::login(std::shared_ptr<domain::Member> user,
                           std::time_t now) {
  user_ = std::move(user);
  loginTime_ = now;
}

void SessionContext::logout() {
  user_.reset();
  loginTime_ = 0;
}

const domain::Member* SessionContext::currentUser() const {
  return user_.get();
}

std::string SessionContext::currentRole() const {
  if (user_) {
    return user_->getRole();
  }
  return {};
}

int SessionContext::currentUserId() const {
  if (user_) {
    return user_->getId();
  }
  return 0;
}

}  // namespace lms::services