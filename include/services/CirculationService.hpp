#ifndef LMS_SERVICES_CIRCULATION_SERVICE_HPP
#define LMS_SERVICES_CIRCULATION_SERVICE_HPP

#include "Library.hpp"
#include "domain/loans/LoanRecord.hpp"
#include "domain/requests/IssueRequest.hpp"
#include "persistence/ILoanRepository.hpp"
#include "persistence/IRequestRepository.hpp"
#include "security/AuthorizationGuard.hpp"
#include "services/FineService.hpp"

#include <ctime>
#include <deque>
#include <optional>
#include <unordered_map>
#include <vector>

namespace lms::services {

/**
 * Owns the checkout / return / reserve / request workflows.  Validates
 * quota, stock, active state, and overdue fines, then records a
 * `LoanRecord` via the repository.
 */
class CirculationService {
 public:
  CirculationService(Library& library,
                     persistence::ILoanRepository& loanRepository,
                     persistence::IRequestRepository& requestRepository,
                     FineService& fineService,
                     security::AuthorizationGuard& guard);

  // ---- Existing loan operations (kept for Librarian direct issue) -----------
  domain::LoanRecord checkoutItem(int userId, int itemId, std::time_t now);
  domain::LoanRecord returnItem(int loanId, std::time_t now);
  void reserveItem(int userId, int itemId);

  std::vector<domain::LoanRecord> activeLoansFor(int userId) const;
  std::vector<domain::LoanRecord> allLoans() const;

  // ---- Student issue requests -----------------------------------------------
  /** Creates a pending issuance request (Student action). */
  domain::IssueRequest requestIssue(int userId, int itemId, std::time_t now);

  /** Pending requests across all students (Librarian view). */
  std::vector<domain::IssueRequest> pendingRequests() const;

  /** Requests belonging to a specific member. */
  std::vector<domain::IssueRequest> requestsFor(int userId) const;

  /** Librarian approves: checks availability and creates the loan. */
  domain::IssueRequest approveRequest(int requestId, std::time_t now);

  /** Librarian rejects with a note. */
  domain::IssueRequest rejectRequest(int requestId, const std::string& note);

 private:
  Library& library_;
  persistence::ILoanRepository& loanRepository_;
  persistence::IRequestRepository& requestRepository_;
  FineService& fineService_;
  security::AuthorizationGuard& guard_;
  std::unordered_map<int, std::deque<int>> reservations_;
  mutable std::vector<domain::LoanRecord> cachedLoans_;
  mutable bool loansLoaded_{false};

  void ensureLoansLoaded() const;
  /** Core checkout logic, used by both the direct `checkoutItem` and the
   *  request-approval path.  Does NOT require a permission — callers are
   *  responsible for gating. */
  domain::LoanRecord doCheckout(int userId, int itemId, std::time_t now);
};

}  // namespace lms::services

#endif  // LMS_SERVICES_CIRCULATION_SERVICE_HPP