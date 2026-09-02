#ifndef LMS_TEST_IN_MEMORY_MEMBER_REPOSITORY_HPP
#define LMS_TEST_IN_MEMORY_MEMBER_REPOSITORY_HPP

#include "domain/users/Admin.hpp"
#include "domain/users/Faculty.hpp"
#include "domain/users/Librarian.hpp"
#include "domain/users/Member.hpp"
#include "domain/users/Student.hpp"
#include "persistence/IMemberRepository.hpp"

#include <memory>
#include <vector>

namespace lms::test {

/**
 * In-memory replacement for `persistence::MemberRepository` used by the
 * service-layer tests.  Skips file I/O entirely.
 */
class InMemoryMemberRepository : public persistence::IMemberRepository {
 public:
  std::vector<std::unique_ptr<domain::Member>> loadAll() override {
    std::vector<std::unique_ptr<domain::Member>> out;
    out.reserve(members_.size());
    for (const auto& m : members_) {
      out.push_back(m->clone());
    }
    return out;
  }

  void saveAll(const std::vector<const domain::Member*>& view) override {
    members_.clear();
    for (const auto* m : view) {
      members_.push_back(m->clone());
    }
  }

  void add(const domain::Member& member) override {
    std::vector<const domain::Member*> view;
    for (const auto& m : members_) {
      view.push_back(m.get());
    }
    view.push_back(&member);
    saveAll(view);
  }

  std::size_t size() const noexcept { return members_.size(); }

 private:
  std::vector<std::unique_ptr<domain::Member>> members_;
};

}  // namespace lms::test

#endif  // LMS_TEST_IN_MEMORY_MEMBER_REPOSITORY_HPP
