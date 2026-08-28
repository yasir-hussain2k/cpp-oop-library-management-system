#ifndef LMS_DOMAIN_LIBRARIAN_HPP
#define LMS_DOMAIN_LIBRARIAN_HPP

#include "domain/users/Member.hpp"

#include <ctime>
#include <memory>
#include <string>

namespace lms::domain {

/**
 * Staff role.  Unlike a Student/Faculty, Librarians perform catalog
 * operations.  The old `assignedBooks` vector is intentionally gone —
 * catalog state is centralised in the Library and accessed through
 * CatalogService.
 */
class Librarian : public Member {
 public:
  Librarian();
  explicit Librarian(int id, const std::string& name);
  Librarian(int id, const std::string& name, const std::string& username,
            const std::string& passwordHash, bool active,
            std::time_t createdAt, std::time_t updatedAt);

  int getMaxBorrowLimit() const override { return 0; }
  int getLoanDurationDays() const override { return 0; }

  std::unique_ptr<Member> clone() const override {
    return std::make_unique<Librarian>(*this);
  }
};

}  // namespace lms::domain

#endif  // LMS_DOMAIN_LIBRARIAN_HPP