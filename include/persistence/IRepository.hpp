#ifndef LMS_PERSISTENCE_IREPOSITORY_HPP
#define LMS_PERSISTENCE_IREPOSITORY_HPP

#include <optional>
#include <string>
#include <vector>

namespace lms::persistence {

/**
 * Generic, type-agnostic repository contract.  Concrete repositories
 * (file-backed, in-memory, …) are substituted in via constructor injection
 * so unit tests can use in-memory fakes.
 *
 * The interface intentionally does not assume any specific on-disk format —
 * each implementation chooses how to serialise `T`.
 */
template <typename T>
class IRepository {
 public:
  virtual ~IRepository() = default;

  /** Returns the persisted records in their natural order. */
  virtual std::vector<T> loadAll() = 0;

  /** Atomically replaces the backing store with `records`. */
  virtual void saveAll(const std::vector<T>& records) = 0;

  /** Inserts a single record.  Implementations decide if a duplicate id is
   *  silently overwritten or rejected. */
  virtual void add(const T& record) = 0;

  /** Optional convenience: find by id.  Default implementation scans. */
  virtual std::optional<T> findById(int id) {
    for (const auto& r : loadAll()) {
      if (lookupId(r) == id) {
        return r;
      }
    }
    return std::nullopt;
  }

 protected:
  /** Hook used by the default `findById`; subclasses can override. */
  static int lookupId(const T& /*record*/) { return -1; }
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_IREPOSITORY_HPP