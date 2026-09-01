#ifndef LMS_PERSISTENCE_REQUEST_REPOSITORY_HPP
#define LMS_PERSISTENCE_REQUEST_REPOSITORY_HPP

#include "domain/requests/IssueRequest.hpp"
#include "persistence/FileRepository.hpp"
#include "persistence/IRequestRepository.hpp"

#include <string>
#include <vector>

namespace lms::persistence {

/**
 * CSV persistence for `IssueRequest` rows
 * (fields: id, member, item, requestDate, decidedDate, status, note).
 */
class RequestRepository : public IRequestRepository {
 public:
  explicit RequestRepository(std::string path);
  ~RequestRepository() override;

  std::vector<domain::IssueRequest> loadAll() override;
  void saveAll(const std::vector<domain::IssueRequest>& requests) override;
  void add(const domain::IssueRequest& request) override;

  const std::string& getPath() const noexcept { return path_; }

 private:
  std::string path_;
  FileRepository<domain::IssueRequest> backing_;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_REQUEST_REPOSITORY_HPP