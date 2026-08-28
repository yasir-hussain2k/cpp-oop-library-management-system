#ifndef LMS_UTILS_HPP
#define LMS_UTILS_HPP

// Legacy compatibility shim.  The clearScreen() utility is preserved so the
// existing main.cpp and tests can keep calling it.  New code should use
// lms::utils::InputValidator and the lms::ui menu instead.
#include "utils/InputValidator.hpp"

void clearScreen();

#endif  // LMS_UTILS_HPP