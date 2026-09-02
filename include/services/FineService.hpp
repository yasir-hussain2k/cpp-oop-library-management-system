#ifndef LMS_SERVICES_FINE_SERVICE_HPP
#define LMS_SERVICES_FINE_SERVICE_HPP

#include "Library.hpp"
#include "domain/billing/BillingRecord.hpp"
#include "persistence/IBillingRepository.hpp"
#include "persistence/IMemberRepository.hpp"
#include "security/AuthorizationGuard.hpp"

#include <string>
#include <vector>

namespace lms::services {

/**
 * Aggregated per-member financial summary.
 */
struct Statement {
  int memberId{0};
  std::string memberName{};
  double totalCharged{0.0};
  double totalPaid{0.0};
  double totalPenalties{0.0};
  double due{0.0};
  std::vector<domain::BillingRecord> records;
};

/**
 * Tracks outstanding fine balances, processes payments, and maintains the
 * billing ledger.  Backed by `IBillingRepository` for persistence and the
 * polymorphic `Member` subclasses that carry the in-memory `fineBalance_`.
 *
 * Every call to `applyPenalty` and `payFine` also persists the updated
 * member list (so violations / balances survive restarts) and appends a
 * ledger entry to `IBillingRepository`.
 */
class FineService {
 public:
  FineService(Library& library, persistence::IMemberRepository& repository,
              persistence::IBillingRepository& billingRepository,
              security::AuthorizationGuard& guard);

  double getBalance(int userId) const;

  void payFine(int userId, double amount);

  void waiveFine(int userId, double amount, const std::string& reason);

  /** Charge a penalty and record it.  Increments violation count when the
   *  balance remains unpaid; auto-blocks at 3 unpaid violations. */
  void applyPenalty(int userId, double amount, const std::string& description);

  Statement statementFor(int userId) const;
  std::vector<Statement> allStatements() const;

 private:
  Library& library_;
  persistence::IMemberRepository& repository_;
  persistence::IBillingRepository& billingRepository_;
  security::AuthorizationGuard& guard_;

  void persistMembers();
  void recordBillingEntry(int memberId, int loanId,
                          domain::BillingType type,
                          const std::string& description,
                          double amount, std::time_t now);
};

}  // namespace lms::services

#endif  // LMS_SERVICES_FINE_SERVICE_HPP