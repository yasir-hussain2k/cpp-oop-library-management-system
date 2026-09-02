#ifndef LMS_PERSISTENCE_BILLING_REPOSITORY_HPP
#define LMS_PERSISTENCE_BILLING_REPOSITORY_HPP

#include "domain/billing/BillingRecord.hpp"
#include "persistence/FileRepository.hpp"
#include "persistence/IBillingRepository.hpp"

#include <string>
#include <vector>

namespace lms::persistence {

/**
 * CSV persistence for the billing ledger
 * (fields: id, member, loan, type, description, amount, date).
 */
class BillingRepository : public IBillingRepository {
 public:
  explicit BillingRepository(std::string path);
  ~BillingRepository() override;

  std::vector<domain::BillingRecord> loadAll() override;
  void saveAll(const std::vector<domain::BillingRecord>& records) override;
  void add(const domain::BillingRecord& record) override;

  const std::string& getPath() const noexcept { return path_; }

 private:
  std::string path_;
  FileRepository<domain::BillingRecord> backing_;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_BILLING_REPOSITORY_HPP