#include "persistence/MemberRepository.hpp"

#include "domain/users/Admin.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Librarian.hpp"
#include "domain/users/Student.hpp"
#include "domain/users/User.hpp"
#include "exceptions/LibraryException.hpp"
#include "persistence/CsvSerializer.hpp"

#include <cerrno>
#include <cstring>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace lms::persistence {

namespace {

std::string statusToString(domain::AccountStatus s) {
  switch (s) {
    case domain::AccountStatus::Active:    return "Active";
    case domain::AccountStatus::Suspended: return "Suspended";
    case domain::AccountStatus::Blocked:   return "Blocked";
  }
  return "Active";
}

domain::AccountStatus statusFromString(const std::string& s) {
  if (s == "Suspended") return domain::AccountStatus::Suspended;
  if (s == "Blocked")   return domain::AccountStatus::Blocked;
  return domain::AccountStatus::Active;
}

std::vector<std::string> serializeMember(const domain::Member& m) {
  std::vector<std::string> fields;
  fields.push_back(m.getRole());
  fields.push_back(std::to_string(m.getId()));
  fields.push_back(m.getName());
  fields.push_back(m.getAccount().username);
  fields.push_back(m.getAccount().passwordHash);
  fields.push_back(m.getAccount().salt);
  fields.push_back(m.isActive() ? "1" : "0");
  fields.push_back(std::to_string(static_cast<long long>(m.getAccount().createdAt)));
  fields.push_back(std::to_string(static_cast<long long>(m.getAccount().updatedAt)));
  fields.push_back(statusToString(m.getAccountStatus()));
  fields.push_back(std::to_string(m.getAccount().violationCount));
  return fields;
}

std::unique_ptr<domain::Member> deserializeMember(
    const std::vector<std::string>& fields) {
  if (fields.size() < 11) {
    throw std::runtime_error("Member row too short");
  }
  const std::string& role = fields[0];
  const int id = std::stoi(fields[1]);
  const std::string& name = fields[2];
  std::unique_ptr<domain::Member> member;
  if (role == "User") {
    member = std::make_unique<domain::User>(id, name);
  } else if (role == "Student") {
    member = std::make_unique<domain::Student>(id, name);
  } else if (role == "Faculty") {
    member = std::make_unique<domain::Faculty>(id, name);
  } else if (role == "Librarian") {
    member = std::make_unique<domain::Librarian>(id, name);
  } else if (role == "Admin") {
    member = std::make_unique<domain::Admin>(id, name);
  } else {
    throw std::runtime_error("Unknown member role: " + role);
  }
  member->getAccount().username = fields[3];
  member->getAccount().passwordHash = fields[4];
  member->getAccount().salt = fields[5];
  member->setActive(fields[6] == "1");
  member->getAccount().createdAt =
      static_cast<std::time_t>(std::stoll(fields[7]));
  member->getAccount().updatedAt =
      static_cast<std::time_t>(std::stoll(fields[8]));
  member->setAccountStatus(statusFromString(fields[9]));
  member->getAccount().violationCount = std::stoi(fields[10]);
  return member;
}

}  // namespace

MemberRepository::MemberRepository(std::string path) : path_(std::move(path)) {}

MemberRepository::~MemberRepository() = default;

std::vector<std::unique_ptr<domain::Member>> MemberRepository::loadAll() {
  std::vector<std::unique_ptr<domain::Member>> result;
  std::ifstream in(path_);
  if (!in) {
    return result;
  }
  std::stringstream buffer;
  buffer << in.rdbuf();
  const std::string text = buffer.str();
  for (const auto& record : CsvSerializer::splitRecords(text)) {
    if (record.empty()) {
      continue;
    }
    try {
      const auto fields = CsvSerializer::decodeRecord(record);
      if (fields.empty()) {
        continue;
      }
      result.push_back(deserializeMember(fields));
    } catch (...) {
      continue;
    }
  }
  return result;
}

void MemberRepository::saveAll(
    const std::vector<const domain::Member*>& members) {
  const std::string tmp = path_ + ".tmp";
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    if (!out) {
      throw lms::exceptions::DataPersistenceException(
          "Cannot open for write: " + tmp);
    }
    for (const auto* m : members) {
      out << CsvSerializer::encodeRecord(serializeMember(*m));
    }
  }
  if (std::rename(tmp.c_str(), path_.c_str()) != 0) {
    throw lms::exceptions::DataPersistenceException(
        std::string("Atomic rename failed: ") + std::strerror(errno));
  }
}

void MemberRepository::add(const domain::Member& member) {
  std::vector<const domain::Member*> members;
  for (const auto& existing : loadAll()) {
    members.push_back(existing.get());
  }
  members.push_back(&member);
  saveAll(members);
}

}  // namespace lms::persistence
