#include "persistence/RequestRepository.hpp"

#include <string>
#include <vector>

namespace lms::persistence {

namespace {

std::string statusToString(domain::RequestStatus s) {
  switch (s) {
    case domain::RequestStatus::Pending:  return "Pending";
    case domain::RequestStatus::Approved: return "Approved";
    case domain::RequestStatus::Rejected: return "Rejected";
  }
  return "Pending";
}

domain::RequestStatus statusFromString(const std::string& s) {
  if (s == "Approved") return domain::RequestStatus::Approved;
  if (s == "Rejected") return domain::RequestStatus::Rejected;
  return domain::RequestStatus::Pending;
}

std::vector<std::string> serializeRequest(const domain::IssueRequest& r) {
  return {
      std::to_string(r.requestId),
      std::to_string(r.memberId),
      std::to_string(r.itemId),
      std::to_string(static_cast<long long>(r.requestDate)),
      std::to_string(static_cast<long long>(r.decidedDate)),
      statusToString(r.status),
      r.note,
  };
}

domain::IssueRequest deserializeRequest(const std::vector<std::string>& fields) {
  if (fields.size() < 7) {
    throw std::runtime_error("Request row too short");
  }
  domain::IssueRequest r;
  r.requestId = std::stoi(fields[0]);
  r.memberId = std::stoi(fields[1]);
  r.itemId = std::stoi(fields[2]);
  r.requestDate = static_cast<std::time_t>(std::stoll(fields[3]));
  r.decidedDate = static_cast<std::time_t>(std::stoll(fields[4]));
  r.status = statusFromString(fields[5]);
  r.note = fields[6];
  return r;
}

}  // namespace

RequestRepository::RequestRepository(std::string path)
    : path_(path), backing_(path, serializeRequest, deserializeRequest) {}

RequestRepository::~RequestRepository() = default;

std::vector<domain::IssueRequest> RequestRepository::loadAll() {
  return backing_.loadAll();
}

void RequestRepository::saveAll(
    const std::vector<domain::IssueRequest>& requests) {
  backing_.saveAll(requests);
}

void RequestRepository::add(const domain::IssueRequest& request) {
  backing_.add(request);
}

}  // namespace lms::persistence