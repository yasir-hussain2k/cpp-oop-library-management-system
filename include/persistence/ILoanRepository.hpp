#ifndef LMS_PERSISTENCE_I_LOAN_REPOSITORY_HPP
#define LMS_PERSISTENCE_I_LOAN_REPOSITORY_HPP

#include "domain/loans/LoanRecord.hpp"

#include <vector>

namespace lms::persistence {

class ILoanRepository {
 public:
  virtual ~ILoanRepository() = default;
  virtual std::vector<domain::LoanRecord> loadAll() = 0;
  virtual void saveAll(const std::vector<domain::LoanRecord>& loans) = 0;
  virtual void add(const domain::LoanRecord& loan) = 0;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_I_LOAN_REPOSITORY_HPP
