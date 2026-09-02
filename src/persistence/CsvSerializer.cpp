#include "persistence/CsvSerializer.hpp"

#include <sstream>

namespace lms::persistence {

std::string CsvSerializer::encodeField(const std::string& field) {
  const bool needsQuotes = field.find_first_of(",\"\n\r") != std::string::npos;
  if (!needsQuotes) {
    return field;
  }
  std::string out;
  out.reserve(field.size() + 2);
  out.push_back(kQuote);
  for (char c : field) {
    if (c == kQuote) {
      out.push_back(kQuote);
    }
    out.push_back(c);
  }
  out.push_back(kQuote);
  return out;
}

std::string CsvSerializer::decodeField(const std::string& field) {
  if (field.size() >= 2 && field.front() == kQuote && field.back() == kQuote) {
    std::string out;
    out.reserve(field.size() - 2);
    for (std::size_t i = 1; i + 1 < field.size(); ++i) {
      if (field[i] == kQuote && i + 2 < field.size() && field[i + 1] == kQuote) {
        out.push_back(kQuote);
        ++i;
      } else {
        out.push_back(field[i]);
      }
    }
    return out;
  }
  return field;
}

std::string CsvSerializer::encodeRecord(
    const std::vector<std::string>& fields) {
  std::string out;
  for (std::size_t i = 0; i < fields.size(); ++i) {
    if (i > 0) {
      out.push_back(kDelimiter);
    }
    out += encodeField(fields[i]);
  }
  out.push_back(kRecordSeparator);
  return out;
}

std::vector<std::string> CsvSerializer::decodeRecord(const std::string& line) {
  std::vector<std::string> fields;
  if (line.empty()) {
    return fields;
  }
  std::string current;
  bool inQuotes = false;
  for (std::size_t i = 0; i < line.size(); ++i) {
    const char c = line[i];
    if (inQuotes) {
      if (c == kQuote) {
        if (i + 1 < line.size() && line[i + 1] == kQuote) {
          current.push_back(kQuote);
          ++i;
        } else {
          inQuotes = false;
        }
      } else {
        current.push_back(c);
      }
    } else {
      if (c == kQuote) {
        inQuotes = true;
      } else if (c == kDelimiter) {
        fields.push_back(decodeField(current));
        current.clear();
      } else {
        current.push_back(c);
      }
    }
  }
  fields.push_back(decodeField(current));
  return fields;
}

std::vector<std::string> CsvSerializer::splitRecords(const std::string& text) {
  std::vector<std::string> records;
  std::string current;
  bool inQuotes = false;
  for (std::size_t i = 0; i < text.size(); ++i) {
    const char c = text[i];
    if (c == kQuote) {
      inQuotes = !inQuotes;
      current.push_back(c);
    } else if ((c == '\n' || c == '\r') && !inQuotes) {
      if (c == '\r' && i + 1 < text.size() && text[i + 1] == '\n') {
        ++i;
      }
      if (!current.empty()) {
        records.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(c);
    }
  }
  if (!current.empty()) {
    records.push_back(current);
  }
  return records;
}

}  // namespace lms::persistence