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
  return user_.lock().get();
}

std::string SessionContext::currentRole() const {
  if (auto user = user_.lock()) {
    return user->getRole();
  }
  return {};
}

int SessionContext::currentUserId() const {
  if (auto user = user_.lock()) {
    return user->getId();
  }
  return 0;
}

}  // namespace lms::services