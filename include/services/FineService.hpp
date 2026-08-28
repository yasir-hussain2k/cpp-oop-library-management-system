#ifndef LMS_SERVICES_FINE_SERVICE_HPP
#define LMS_SERVICES_FINE_SERVICE_HPP

#include "Library.hpp"
#include "persistence/IMemberRepository.hpp"
#include "security/AuthorizationGuard.hpp"

#include <string>

namespace lms::services {

/**
 * Tracks outstanding fine balances and processes payments.  Backed by the
 * polymorphic `Member` subclasses (Student / Faculty) that carry the
 * `fineBalance_` field.
 */
class FineService {
 public:
  FineService(Library& library, persistence::IMemberRepository& repository,
              security::AuthorizationGuard& guard);

  double getBalance(int userId) const;

  void payFine(int userId, double amount);

  void waiveFine(int userId, double amount, const std::string& reason);

  /** Internal: add a penalty to a member's balance. */
  void applyPenalty(int userId, double amount);

 private:
  Library& library_;
  persistence::IMemberRepository& repository_;
  security::AuthorizationGuard& guard_;
};

}  // namespace lms::services

#endif  // LMS_SERVICES_FINE_SERVICE_HPP
