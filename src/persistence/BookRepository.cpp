#include "persistence/BookRepository.hpp"

#include "domain/items/Book.hpp"
#include "domain/items/Magazine.hpp"
#include "domain/items/ResearchPaper.hpp"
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

std::vector<std::string> serializeItem(const domain::LibraryItem& item) {
  std::vector<std::string> fields;
  fields.push_back(item.typeName());
  fields.push_back(std::to_string(item.getId()));
  fields.push_back(item.getTitle());
  fields.push_back(std::to_string(item.getTotalCopies()));
  fields.push_back(std::to_string(item.getAvailableCopies()));

  if (item.typeName() == "Book") {
    const auto& book = static_cast<const domain::Book&>(item);
    fields.push_back(book.getAuthor());
    fields.push_back(book.getGenre());
    fields.push_back(std::to_string(book.getPublicationYear()));
    fields.push_back(book.getShelfLocation());
  } else if (item.typeName() == "Magazine") {
    const auto& mag = static_cast<const domain::Magazine&>(item);
    fields.push_back(mag.getEditor());
    fields.push_back(std::to_string(mag.getIssueNumber()));
    fields.push_back(std::to_string(mag.getPublicationMonth()));
    fields.push_back(std::to_string(mag.getPublicationYear()));
  } else if (item.typeName() == "ResearchPaper") {
    const auto& paper = static_cast<const domain::ResearchPaper&>(item);
    fields.push_back(paper.getDoi());
    fields.push_back(paper.getJournal());
    fields.push_back(paper.isPeerReviewed() ? "1" : "0");
  } else {
    throw std::runtime_error("Unknown LibraryItem subtype: " +
                             item.typeName());
  }
  return fields;
}

std::unique_ptr<domain::LibraryItem> deserializeItem(
    const std::vector<std::string>& fields) {
  if (fields.size() < 5) {
    throw std::runtime_error("Item row too short");
  }
  const std::string& type = fields[0];
  const int id = std::stoi(fields[1]);
  const std::string& title = fields[2];
  const int total = std::stoi(fields[3]);
  const int avail = std::stoi(fields[4]);

  if (type == "Book") {
    if (fields.size() < 9) {
      throw std::runtime_error("Book row too short");
    }
    auto book = std::make_unique<domain::Book>(
        id, title, fields[5], fields[6], std::stoi(fields[7]), fields[8],
        total);
    book->setAvailableCopies(avail);
    return book;
  }
  if (type == "Magazine") {
    if (fields.size() < 9) {
      throw std::runtime_error("Magazine row too short");
    }
    auto mag = std::make_unique<domain::Magazine>(
        id, title, fields[5], std::stoi(fields[6]), std::stoi(fields[7]),
        std::stoi(fields[8]));
    mag->setAvailableCopies(avail);
    return mag;
  }
  if (type == "ResearchPaper") {
    if (fields.size() < 8) {
      throw std::runtime_error("ResearchPaper row too short");
    }
    auto paper = std::make_unique<domain::ResearchPaper>(
        id, title, fields[5], fields[6], fields[7] == "1");
    paper->setAvailableCopies(avail);
    return paper;
  }
  throw std::runtime_error("Unknown LibraryItem type: " + type);
}

}  // namespace

BookRepository::BookRepository(std::string path) : path_(std::move(path)) {}

std::vector<std::unique_ptr<domain::LibraryItem>> BookRepository::loadAll() {
  std::vector<std::unique_ptr<domain::LibraryItem>> result;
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
      result.push_back(deserializeItem(fields));
    } catch (...) {
      continue;
    }
  }
  return result;
}

void BookRepository::saveAll(
    const std::vector<const domain::LibraryItem*>& items) {
  const std::string tmp = path_ + ".tmp";
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    if (!out) {
      throw lms::exceptions::DataPersistenceException(
          "Cannot open for write: " + tmp);
    }
    for (const auto* item : items) {
      out << CsvSerializer::encodeRecord(serializeItem(*item));
    }
  }
  if (std::rename(tmp.c_str(), path_.c_str()) != 0) {
    throw lms::exceptions::DataPersistenceException(
        std::string("Atomic rename failed: ") + std::strerror(errno));
  }
}

void BookRepository::add(const domain::LibraryItem& item) {
  std::vector<const domain::LibraryItem*> items;
  for (const auto& existing : loadAll()) {
    items.push_back(existing.get());
  }
  items.push_back(&item);
  saveAll(items);
}

}  // namespace lms::persistence