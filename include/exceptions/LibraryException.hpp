#ifndef LMS_EXCEPTIONS_LIBRARY_EXCEPTION_HPP
#define LMS_EXCEPTIONS_LIBRARY_EXCEPTION_HPP

#include <stdexcept>
#include <string>

namespace lms::exceptions {

/**
 * Base class for every domain-specific exception the LMS throws.  Lets
 * callers `catch (const LibraryException&)` and recover cleanly without
 * parsing `what()` strings.
 */
class LibraryException : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class DuplicateItemException : public LibraryException {
 public:
  explicit DuplicateItemException(int id)
      : LibraryException("Duplicate item id: " + std::to_string(id)) {}
};

class ItemNotFoundException : public LibraryException {
 public:
  explicit ItemNotFoundException(int id)
      : LibraryException("Item not found: " + std::to_string(id)) {}
};

class MemberNotFoundException : public LibraryException {
 public:
  explicit MemberNotFoundException(int id)
      : LibraryException("Member not found: " + std::to_string(id)) {}
};

class LoanNotFoundException : public LibraryException {
 public:
  explicit LoanNotFoundException(int loanId)
      : LibraryException("Loan not found: " + std::to_string(loanId)) {}
};

class LoanLimitExceededException : public LibraryException {
 public:
  LoanLimitExceededException(int userId, int limit)
      : LibraryException("Member " + std::to_string(userId) +
                         " has reached the borrow limit of " +
                         std::to_string(limit) + ".") {}
};

class ItemUnavailableException : public LibraryException {
 public:
  explicit ItemUnavailableException(int itemId)
      : LibraryException("Item " + std::to_string(itemId) +
                         " has no available copies.") {}
};

class UnauthorizedAccessException : public LibraryException {
 public:
  explicit UnauthorizedAccessException(const std::string& action)
      : LibraryException("Unauthorized: action '" + action +
                         "' is not permitted for the current role.") {}
};

class InvalidInputException : public LibraryException {
 public:
  explicit InvalidInputException(const std::string& msg)
      : LibraryException("Invalid input: " + msg) {}
};

class DataPersistenceException : public LibraryException {
 public:
  explicit DataPersistenceException(const std::string& msg)
      : LibraryException("Data persistence error: " + msg) {}
};

class AuthenticationException : public LibraryException {
 public:
  explicit AuthenticationException(const std::string& msg)
      : LibraryException("Authentication error: " + msg) {}
};

}  // namespace lms::exceptions

#endif  // LMS_EXCEPTIONS_LIBRARY_EXCEPTION_HPP