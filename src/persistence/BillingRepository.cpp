#include "persistence/BillingRepository.hpp"

#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace lms::persistence {

namespace {

std::string typeToString(domain::BillingType t) {
  switch (t) {
    case domain::BillingType::Charge:   return "Charge";
    case domain::BillingType::Penalty:  return "Penalty";
    case domain::BillingType::Payment:  return "Payment";
  }
  return "Charge";
}

domain::BillingType typeFromString(const std::string& s) {
  if (s == "Penalty") return domain::BillingType::Penalty;
  if (s == "Payment") return domain::BillingType::Payment;
  return domain::BillingType::Charge;
}

std::string formatAmount(double amount) {
  std::ostringstream os;
  os << std::fixed << std::setprecision(2) << amount;
  return os.str();
}

double parseAmount(const std::string& s) {
  return std::stod(s);
}

std::vector<std::string> serializeRecord(const domain::BillingRecord& r) {
  return {
      std::to_string(r.recordId),
      std::to_string(r.memberId),
      std::to_string(r.loanId),
      typeToString(r.type),
      r.description,
      formatAmount(r.amount),
      std::to_string(static_cast<long long>(r.date)),
  };
}

domain::BillingRecord deserializeRecord(const std::vector<std::string>& fields) {
  if (fields.size() < 7) {
    throw std::runtime_error("Billing row too short");
  }
  domain::BillingRecord r;
  r.recordId = std::stoi(fields[0]);
  r.memberId = std::stoi(fields[1]);
  r.loanId = std::stoi(fields[2]);
  r.type = typeFromString(fields[3]);
  r.description = fields[4];
  r.amount = parseAmount(fields[5]);
  r.date = static_cast<std::time_t>(std::stoll(fields[6]));
  return r;
}

}  // namespace

BillingRepository::BillingRepository(std::string path)
    : path_(path), backing_(path, serializeRecord, deserializeRecord) {}

BillingRepository::~BillingRepository() = default;

std::vector<domain::BillingRecord> BillingRepository::loadAll() {
  return backing_.loadAll();
}

void BillingRepository::saveAll(
    const std::vector<domain::BillingRecord>& records) {
  backing_.saveAll(records);
}

void BillingRepository::add(const domain::BillingRecord& record) {
  backing_.add(record);
}

}  // namespace lms::persistence