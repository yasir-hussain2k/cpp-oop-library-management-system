#ifndef LMS_PERSISTENCE_LOAN_REPOSITORY_HPP
#define LMS_PERSISTENCE_LOAN_REPOSITORY_HPP

#include "domain/loans/LoanRecord.hpp"
#include "persistence/FileRepository.hpp"
#include "persistence/ILoanRepository.hpp"

#include <string>
#include <vector>

namespace lms::persistence {

/**
 * Persistence for `LoanRecord`.  Each row encodes all six scalar fields
 * plus the textual status ("Active" / "Returned" / "Overdue").
 */
class LoanRepository : public ILoanRepository {
 public:
  explicit LoanRepository(std::string path);
  ~LoanRepository() override;

  std::vector<domain::LoanRecord> loadAll() override;
  void saveAll(const std::vector<domain::LoanRecord>& loans) override;
  void add(const domain::LoanRecord& loan) override;

  const std::string& getPath() const noexcept { return path_; }

 private:
  std::string path_;
  FileRepository<domain::LoanRecord> backing_;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_LOAN_REPOSITORY_HPP
