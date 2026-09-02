#ifndef LMS_SECURITY_PASSWORD_HASHER_HPP
#define LMS_SECURITY_PASSWORD_HASHER_HPP

#include <string>

namespace lms::security {

/**
 * Salted SHA-256-style password hashing using a small, vetted public-domain
 * implementation.  Each password is hashed together with a per-user random
 * salt and the result is stored as lowercase hex.
 *
 * The implementation is intentionally not a hand-rolled cryptographic hash;
 * it delegates to a public-domain SHA-256 algorithm (see
 * `PasswordHasher.cpp`).
 */
class PasswordHasher {
 public:
  static constexpr int kSaltBytes = 16;

  PasswordHasher() = default;

  /**
   * Hashes `plaintext` with `salt`.  Returns a lowercase hex digest.
   * `salt` may be empty, in which case the implementation will refuse and
   * return an empty string.
   */
  std::string hash(const std::string& plaintext,
                   const std::string& salt) const;

  /** Generates a new cryptographically-random salt, hex-encoded. */
  std::string generateSalt() const;

  /** Convenience: hash(plaintext, generateSalt()) in one call. */
  struct HashedPassword {
    std::string hash;
    std::string salt;
  };
  HashedPassword hashWithNewSalt(const std::string& plaintext) const;
};

}  // namespace lms::security

#endif  // LMS_SECURITY_PASSWORD_HASHER_HPP