#ifndef LMS_TEST_IN_MEMORY_REQUEST_REPOSITORY_HPP
#define LMS_TEST_IN_MEMORY_REQUEST_REPOSITORY_HPP

#include "domain/requests/IssueRequest.hpp"
#include "persistence/IRequestRepository.hpp"

#include <vector>

namespace lms::test {

class InMemoryRequestRepository : public persistence::IRequestRepository {
 public:
  std::vector<domain::IssueRequest> loadAll() override { return requests_; }

  void saveAll(const std::vector<domain::IssueRequest>& requests) override {
    requests_ = requests;
  }

  void add(const domain::IssueRequest& request) override {
    requests_.push_back(request);
  }

 private:
  std::vector<domain::IssueRequest> requests_;
};

}  // namespace lms::test

#endif  // LMS_TEST_IN_MEMORY_REQUEST_REPOSITORY_HPP