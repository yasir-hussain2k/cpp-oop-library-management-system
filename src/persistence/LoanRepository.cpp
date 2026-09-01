#include "persistence/LoanRepository.hpp"

#include <stdexcept>
#include <string>
#include <vector>

namespace lms::persistence {

namespace {

std::string statusToString(domain::LoanStatus s) {
  switch (s) {
    case domain::LoanStatus::Active:   return "Active";
    case domain::LoanStatus::Returned: return "Returned";
    case domain::LoanStatus::Overdue:  return "Overdue";
  }
  return "Active";
}

domain::LoanStatus statusFromString(const std::string& s) {
  if (s == "Returned") return domain::LoanStatus::Returned;
  if (s == "Overdue")  return domain::LoanStatus::Overdue;
  return domain::LoanStatus::Active;
}

std::vector<std::string> serializeLoan(const domain::LoanRecord& l) {
  return {
      std::to_string(l.loanId),
      std::to_string(l.memberId),
      std::to_string(l.itemId),
      std::to_string(static_cast<long long>(l.checkoutDate)),
      std::to_string(static_cast<long long>(l.dueDate)),
      std::to_string(static_cast<long long>(l.returnDate)),
      statusToString(l.status),
  };
}

domain::LoanRecord deserializeLoan(const std::vector<std::string>& fields) {
  if (fields.size() < 7) {
    throw std::runtime_error("Loan row too short");
  }
  domain::LoanRecord loan;
  loan.loanId = std::stoi(fields[0]);
  loan.memberId = std::stoi(fields[1]);
  loan.itemId = std::stoi(fields[2]);
  loan.checkoutDate = static_cast<std::time_t>(std::stoll(fields[3]));
  loan.dueDate = static_cast<std::time_t>(std::stoll(fields[4]));
  loan.returnDate = static_cast<std::time_t>(std::stoll(fields[5]));
  loan.status = statusFromString(fields[6]);
  return loan;
}

}  // namespace

LoanRepository::LoanRepository(std::string path)
    : path_(path), backing_(path, serializeLoan, deserializeLoan) {}

LoanRepository::~LoanRepository() = default;

std::vector<domain::LoanRecord> LoanRepository::loadAll() {
  return backing_.loadAll();
}

void LoanRepository::saveAll(const std::vector<domain::LoanRecord>& loans) {
  backing_.saveAll(loans);
}

void LoanRepository::add(const domain::LoanRecord& loan) {
  backing_.add(loan);
}

}  // namespace lms::persistence
