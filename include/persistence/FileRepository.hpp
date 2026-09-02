#ifndef LMS_PERSISTENCE_FILE_REPOSITORY_HPP
#define LMS_PERSISTENCE_FILE_REPOSITORY_HPP

#include "exceptions/LibraryException.hpp"
#include "persistence/CsvSerializer.hpp"
#include "persistence/IRepository.hpp"

#include <cerrno>
#include <cstring>
#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

namespace lms::persistence {

/**
 * Generic CSV file repository.  Concrete repositories (BookRepository,
 * MemberRepository, LoanRepository) plug in (de)serialisation lambdas.
 *
 * Writes are atomic: the contents are first written to `<path>.tmp` and
 * then renamed into place.  That prevents leaving a half-written file on
 * disk if the process is killed mid-save.
 */
template <typename T>
class FileRepository : public IRepository<T> {
 public:
  using Serializer = std::function<std::vector<std::string>(const T&)>;
  using Deserializer = std::function<T(const std::vector<std::string>&)>;

  FileRepository(std::string path, Serializer serializer,
                 Deserializer deserializer);

  std::vector<T> loadAll() override;
  void saveAll(const std::vector<T>& records) override;
  void add(const T& record) override;

  const std::string& getPath() const noexcept { return path_; }

 private:
  std::string path_;
  Serializer serializer_;
  Deserializer deserializer_;
};

template <typename T>
FileRepository<T>::FileRepository(std::string path, Serializer serializer,
                                  Deserializer deserializer)
    : path_(std::move(path)),
      serializer_(std::move(serializer)),
      deserializer_(std::move(deserializer)) {}

template <typename T>
std::vector<T> FileRepository<T>::loadAll() {
  std::vector<T> records;
  std::ifstream in(path_);
  if (!in) {
    return records;  // First run: file simply does not exist.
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
      records.push_back(deserializer_(fields));
    } catch (...) {
      // Skip malformed lines rather than aborting startup.
      continue;
    }
  }
  return records;
}

template <typename T>
void FileRepository<T>::saveAll(const std::vector<T>& records) {
  const std::string tmp = path_ + ".tmp";
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    if (!out) {
      throw lms::exceptions::DataPersistenceException(
          "Cannot open for write: " + tmp);
    }
    for (const auto& record : records) {
      out << CsvSerializer::encodeRecord(serializer_(record));
    }
  }
  if (std::rename(tmp.c_str(), path_.c_str()) != 0) {
    throw lms::exceptions::DataPersistenceException(
        std::string("Atomic rename failed: ") + std::strerror(errno));
  }
}

template <typename T>
void FileRepository<T>::add(const T& record) {
  auto records = loadAll();
  records.push_back(record);
  saveAll(records);
}

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_FILE_REPOSITORY_HPP