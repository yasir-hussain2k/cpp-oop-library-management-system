#ifndef LMS_PERSISTENCE_MEMBER_REPOSITORY_HPP
#define LMS_PERSISTENCE_MEMBER_REPOSITORY_HPP

#include "domain/users/Member.hpp"
#include "persistence/IMemberRepository.hpp"

#include <memory>
#include <string>
#include <vector>

namespace lms::persistence {

/**
 * Persistence for `Member`.  Each row carries an explicit role column so
 * the polymorphic subclass can be reconstructed at load time.
 */
class MemberRepository : public IMemberRepository {
 public:
  explicit MemberRepository(std::string path);
  ~MemberRepository() override;

  std::vector<std::unique_ptr<domain::Member>> loadAll() override;
  void saveAll(const std::vector<const domain::Member*>& members) override;
  void add(const domain::Member& member) override;

  const std::string& getPath() const noexcept { return path_; }

 private:
  std::string path_;
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_MEMBER_REPOSITORY_HPP
