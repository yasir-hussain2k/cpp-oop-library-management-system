#ifndef LMS_PERSISTENCE_I_BILLING_REPOSITORY_HPP
#define LMS_PERSISTENCE_I_BILLING_REPOSITORY_HPP

#include "domain/billing/BillingRecord.hpp"

#include <vector>

namespace lms::persistence {

/**
 * Persistence boundary for the per-member billing ledger.
 */
class IBillingRepository {
 public:
  virtual ~IBillingRepository() = default;
  virtual std::vector<domain::BillingRecord> loadAll() = 0;
  virtual void saveAll(const std::vector<domain::BillingRecord>& records) = 0;
  virtual void add(const domain::BillingRecord& record) = 0;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_I_BILLING_REPOSITORY_HPP