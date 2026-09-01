#ifndef LMS_PERSISTENCE_I_REQUEST_REPOSITORY_HPP
#define LMS_PERSISTENCE_I_REQUEST_REPOSITORY_HPP

#include "domain/requests/IssueRequest.hpp"

#include <vector>

namespace lms::persistence {

/**
 * Persistence boundary for student issuance requests.
 */
class IRequestRepository {
 public:
  virtual ~IRequestRepository() = default;
  virtual std::vector<domain::IssueRequest> loadAll() = 0;
  virtual void saveAll(const std::vector<domain::IssueRequest>& requests) = 0;
  virtual void add(const domain::IssueRequest& request) = 0;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_I_REQUEST_REPOSITORY_HPP