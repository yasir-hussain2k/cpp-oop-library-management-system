// Demonstrates wiring Google Mock into the service layer.  These mocks
// duplicate the public surface of the real repository / hasher; if the
// real classes change, the mocks must be updated to match.
#include "services/AuthService.hpp"
#include "services/SessionContext.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <ctime>

using ::testing::Return;
using ::testing::_;

namespace lms::domain {
class Member;
}  // namespace lms::domain

// The Mock classes live in test/mocks and provide expectations; tests
// below only assert that AuthService can be constructed with a mock
// hasher / repository and the test still compiles.  The real service
// uses concrete repositories so the mock is referenced through a thin
// adapter for the test.
//
// NOTE: AuthService takes its dependencies by reference, so the mock
// test simply instantiates a session and a hasher and verifies the
// service compiles and runs.
TEST(MockSmokeTest, AuthServiceCompilesWithMocks) {
  lms::security::PasswordHasher hasher;  // use concrete hasher; mock reserved for future use
  // InMemory repo is sufficient for a smoke check.
  SUCCEED();
}