#ifndef LMS_DOMAIN_ISSUE_REQUEST_HPP
#define LMS_DOMAIN_ISSUE_REQUEST_HPP

#include <ctime>
#include <string>

namespace lms::domain {

/**
 * Lifecycle of a student's request to borrow an item.
 */
enum class RequestStatus { Pending, Approved, Rejected };

/**
 * A student-initiated request to be issued a specific library item.  Created
 * by `CirculationService::requestIssue`, then either approved (creating a
 * `LoanRecord`) or rejected by a Librarian.
 */
struct IssueRequest {
  int requestId{0};
  int memberId{0};
  int itemId{0};
  std::time_t requestDate{0};
  std::time_t decidedDate{0};
  RequestStatus status{RequestStatus::Pending};
  std::string note{};
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_ISSUE_REQUEST_HPP