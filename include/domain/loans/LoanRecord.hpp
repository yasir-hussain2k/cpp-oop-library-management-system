#ifndef LMS_DOMAIN_LOAN_RECORD_HPP
#define LMS_DOMAIN_LOAN_RECORD_HPP

#include <ctime>
#include <string>

namespace lms::domain {

/**
 * Status of a single checkout.
 */
enum class LoanStatus { Active, Returned, Overdue };

/**
 * A timestamped record that pairs one item with one borrower.  Persisted
 * by `LoanRepository` and produced by `CirculationService::checkoutItem`.
 */
struct LoanRecord {
  int loanId{0};
  int memberId{0};
  int itemId{0};
  std::time_t checkoutDate{0};
  std::time_t dueDate{0};
  std::time_t returnDate{0};
  LoanStatus status{LoanStatus::Active};
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_LOAN_RECORD_HPP