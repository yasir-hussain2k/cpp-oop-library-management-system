#ifndef LMS_TEST_IN_MEMORY_LOAN_REPOSITORY_HPP
#define LMS_TEST_IN_MEMORY_LOAN_REPOSITORY_HPP

#include "domain/loans/LoanRecord.hpp"
#include "persistence/ILoanRepository.hpp"

#include <vector>

namespace lms::test {

class InMemoryLoanRepository : public persistence::ILoanRepository {
 public:
  std::vector<lms::domain::LoanRecord> loadAll() override { return loans_; }

  void saveAll(const std::vector<lms::domain::LoanRecord>& loans) override {
    loans_ = loans;
  }

  void add(const lms::domain::LoanRecord& loan) override { loans_.push_back(loan); }

 private:
  std::vector<lms::domain::LoanRecord> loans_;
};

}  // namespace lms::test

#endif  // LMS_TEST_IN_MEMORY_LOAN_REPOSITORY_HPP
