#ifndef LMS_UTILS_INPUT_VALIDATOR_HPP
#define LMS_UTILS_INPUT_VALIDATOR_HPP

#include <istream>
#include <ostream>
#include <string>

namespace lms::utils {

/**
 * Defensive `std::cin` wrapper utilities.  Every call clears the failure
 * state, discards the rest of the offending line, and loops until the
 * caller gets a usable value.
 */
class InputValidator {
 public:
  /**
   * Reads an integer in [lo, hi].  Loops on non-numeric input or values
   * outside the range, reprompting with `prompt`.
   */
  static int getIntInRange(std::istream& in, std::ostream& out,
                           const std::string& prompt, int lo, int hi);

  /**
   * Reads a non-empty line (leading and trailing whitespace trimmed).  On
   * EOF returns an empty string.
   */
  static std::string getNonEmptyLine(std::istream& in, std::ostream& out,
                                     const std::string& prompt);

  /**
   * Prompts and reads a line.  Empty lines are accepted.  Used for free-form
   * text input where the empty value has meaning.
   */
  static std::string getLine(std::istream& in, std::ostream& out,
                             const std::string& prompt);

  /**
   * Prompts and reads a password.  Echo is disabled character-by-character
   * on Windows (`_getch`); on POSIX the input is read plainly.  The
   * returned string is the raw password; callers are responsible for
   * hashing before storage.
   */
  static std::string getPassword(std::istream& in, std::ostream& out,
                                 const std::string& prompt);
};

}  // namespace lms::utils

#endif  // LMS_UTILS_INPUT_VALIDATOR_HPP