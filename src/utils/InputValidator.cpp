#include "utils/InputValidator.hpp"

#include <cctype>
#include <iostream>
#include <limits>
#include <string>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace lms::utils {

namespace {

void discardRestOfLine(std::istream& in) {
  in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string trim(const std::string& s) {
  std::size_t start = 0;
  while (start < s.size() &&
         std::isspace(static_cast<unsigned char>(s[start]))) {
    ++start;
  }
  std::size_t end = s.size();
  while (end > start &&
         std::isspace(static_cast<unsigned char>(s[end - 1]))) {
    --end;
  }
  return s.substr(start, end - start);
}

}  // namespace

int InputValidator::getIntInRange(std::istream& in, std::ostream& out,
                                  const std::string& prompt, int lo,
                                  int hi) {
  while (true) {
    out << prompt;
    out.flush();
    int value;
    if (!(in >> value)) {
      in.clear();
      discardRestOfLine(in);
      out << "Invalid number. Please try again.\n";
      continue;
    }
    discardRestOfLine(in);
    if (value < lo || value > hi) {
      out << "Value must be between " << lo << " and " << hi << ".\n";
      continue;
    }
    return value;
  }
}

std::string InputValidator::getNonEmptyLine(std::istream& in,
                                            std::ostream& out,
                                            const std::string& prompt) {
  while (true) {
    out << prompt;
    out.flush();
    std::string line;
    if (!std::getline(in, line)) {
      return {};
    }
    auto trimmed = trim(line);
    if (!trimmed.empty()) {
      return trimmed;
    }
    out << "Input cannot be empty.\n";
  }
}

std::string InputValidator::getLine(std::istream& in, std::ostream& out,
                                    const std::string& prompt) {
  out << prompt;
  out.flush();
  std::string line;
  if (!std::getline(in, line)) {
    return {};
  }
  return trim(line);
}

std::string InputValidator::getPassword(std::istream& in, std::ostream& out,
                                        const std::string& prompt) {
  out << prompt;
  out.flush();
#ifdef _WIN32
  std::string pw;
  while (true) {
    const int c = _getch();
    if (c == '\r' || c == '\n') {
      out << "\n";
      return pw;
    }
    if (c == 8 /* backspace */ && !pw.empty()) {
      pw.pop_back();
      out << "\b \b";
    } else if (c >= 32 && c < 127) {
      pw.push_back(static_cast<char>(c));
      out << '*';
    }
  }
#else
  // POSIX: disable echo, read one char at a time.
  termios oldt;
  tcgetattr(STDIN_FILENO, &oldt);
  termios newt = oldt;
  newt.c_lflag &= ~ECHO;
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  std::string pw;
  std::getline(in, pw);
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  out << "\n";
  return pw;
#endif
}

}  // namespace lms::utils