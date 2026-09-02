#ifndef LMS_DOMAIN_BILLING_RECORD_HPP
#define LMS_DOMAIN_BILLING_RECORD_HPP

#include <ctime>
#include <string>

namespace lms::domain {

/**
 * Kind of billing ledger entry.
 */
enum class BillingType { Charge, Penalty, Payment };

/**
 * One entry in a member's financial ledger.  `Penalty` records are added for
 * late-return fines, `Payment` records for amounts that settle the balance.
 * `Charge` is available for flat borrowing charges.  The ledger backs the
 * per-student detailed bill (charges / paid / due / penalties).
 */
struct BillingRecord {
  int recordId{0};
  int memberId{0};
  int loanId{0};
  BillingType type{BillingType::Charge};
  std::string description{};
  double amount{0.0};
  std::time_t date{0};
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_BILLING_RECORD_HPP