#ifndef LMS_SERVICES_CIRCULATION_SERVICE_HPP
#define LMS_SERVICES_CIRCULATION_SERVICE_HPP

#include "Library.hpp"
#include "domain/loans/LoanRecord.hpp"
#include "persistence/ILoanRepository.hpp"
#include "security/AuthorizationGuard.hpp"
#include "services/FineService.hpp"

#include <ctime>
#include <deque>
#include <optional>
#include <unordered_map>
#include <vector>

namespace lms::services {

/**
 * Owns the checkout / return / reserve workflows.  Validates quota, stock,
 * active state, and overdue fines, then records a `LoanRecord` via the
 * repository.
 */
class CirculationService {
 public:
  CirculationService(Library& library,
                     persistence::ILoanRepository& loanRepository,
                     FineService& fineService,
                     security::AuthorizationGuard& guard);

  domain::LoanRecord checkoutItem(int userId, int itemId, std::time_t now);

  domain::LoanRecord returnItem(int loanId, std::time_t now);

  void reserveItem(int userId, int itemId);

  std::vector<domain::LoanRecord> activeLoansFor(int userId) const;
  std::vector<domain::LoanRecord> allLoans() const;

 private:
  Library& library_;
  persistence::ILoanRepository& loanRepository_;
  FineService& fineService_;
  security::AuthorizationGuard& guard_;
  std::unordered_map<int, std::deque<int>> reservations_;
  mutable std::vector<domain::LoanRecord> cachedLoans_;
  mutable bool loansLoaded_{false};

  void ensureLoansLoaded() const;
};

}  // namespace lms::services

#endif  // LMS_SERVICES_CIRCULATION_SERVICE_HPP
