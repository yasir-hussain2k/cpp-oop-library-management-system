#ifndef LMS_TEST_IN_MEMORY_BILLING_REPOSITORY_HPP
#define LMS_TEST_IN_MEMORY_BILLING_REPOSITORY_HPP

#include "domain/billing/BillingRecord.hpp"
#include "persistence/IBillingRepository.hpp"

#include <vector>

namespace lms::test {

class InMemoryBillingRepository : public persistence::IBillingRepository {
 public:
  std::vector<domain::BillingRecord> loadAll() override { return records_; }

  void saveAll(const std::vector<domain::BillingRecord>& records) override {
    records_ = records;
  }

  void add(const domain::BillingRecord& record) override {
    records_.push_back(record);
  }

 private:
  std::vector<domain::BillingRecord> records_;
};

}  // namespace lms::test

#endif  // LMS_TEST_IN_MEMORY_BILLING_REPOSITORY_HPP