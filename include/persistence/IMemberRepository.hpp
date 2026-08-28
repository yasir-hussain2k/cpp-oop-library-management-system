#ifndef LMS_PERSISTENCE_I_MEMBER_REPOSITORY_HPP
#define LMS_PERSISTENCE_I_MEMBER_REPOSITORY_HPP

#include "domain/users/Member.hpp"

#include <memory>
#include <vector>

namespace lms::persistence {

/**
 * Polymorphic persistence boundary for member accounts.  It deliberately
 * passes owning pointers on load and non-owning views on save so repositories
 * can reconstruct the concrete member subtype without slicing it.
 */
class IMemberRepository {
 public:
  virtual ~IMemberRepository() = default;

  virtual std::vector<std::unique_ptr<domain::Member>> loadAll() = 0;
  virtual void saveAll(const std::vector<const domain::Member*>& members) = 0;
  virtual void add(const domain::Member& member) = 0;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_I_MEMBER_REPOSITORY_HPP
