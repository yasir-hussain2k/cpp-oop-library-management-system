#ifndef LMS_PERSISTENCE_CSV_SERIALIZER_HPP
#define LMS_PERSISTENCE_CSV_SERIALIZER_HPP

#include <string>
#include <vector>

namespace lms::persistence {

/**
 * Tiny, dependency-free CSV helpers.  Field delimiter is `,`, record
 * terminator is `\n`.  Embedded commas, double-quotes, and newlines are
 * escaped by wrapping the field in double-quotes and doubling any literal
 * quote character.
 */
class CsvSerializer {
 public:
  static constexpr char kDelimiter = ',';
  static constexpr char kQuote = '"';
  static constexpr char kRecordSeparator = '\n';

  /** Encodes a single field (escaping as needed). */
  static std::string encodeField(const std::string& field);

  /** Decodes a single field (undoing the escape rules). */
  static std::string decodeField(const std::string& field);

  /** Encodes a record from a vector of string fields. */
  static std::string encodeRecord(const std::vector<std::string>& fields);

  /**
   * Decodes one logical CSV record from `line` (which may have been
   * stripped of the trailing newline).  Returns an empty vector on a blank
   * line.
   */
  static std::vector<std::string> decodeRecord(const std::string& line);

  /**
   * Splits `text` into a vector of record strings, one per line.  Honours
   * quoted fields that span newlines.  Malformed lines (unterminated
   * quotes) are skipped rather than throwing, so a single corrupt row does
   * not crash the application.
   */
  static std::vector<std::string> splitRecords(const std::string& text);
};

}  // namespace lms::persistence

#endif  // LMS_PERSISTENCE_CSV_SERIALIZER_HPP