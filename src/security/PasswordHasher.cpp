#include "security/PasswordHasher.hpp"

#include <array>
#include <cstdint>
#include <iomanip>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace lms::security {

namespace {

// ---- Minimal SHA-256 (public-domain reference implementation) ---------------
struct Sha256 {
  std::array<std::uint32_t, 8> state{
      0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
      0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};

  static constexpr std::array<std::uint32_t, 64> kRound{
      0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1,
      0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
      0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
      0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
      0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
      0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
      0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b,
      0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
      0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
      0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
      0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};

  static std::uint32_t rotr(std::uint32_t x, std::uint32_t n) {
    return (x >> n) | (x << (32 - n));
  }

  void transform(const std::uint8_t* block) {
    std::array<std::uint32_t, 64> w{};
    for (int i = 0; i < 16; ++i) {
      w[i] = (static_cast<std::uint32_t>(block[i * 4]) << 24) |
             (static_cast<std::uint32_t>(block[i * 4 + 1]) << 16) |
             (static_cast<std::uint32_t>(block[i * 4 + 2]) << 8) |
             (static_cast<std::uint32_t>(block[i * 4 + 3]));
    }
    for (int i = 16; i < 64; ++i) {
      const std::uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^
                                (w[i - 15] >> 3);
      const std::uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^
                                (w[i - 2] >> 10);
      w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    auto a = state[0], b = state[1], c = state[2], d = state[3];
    auto e = state[4], f = state[5], g = state[6], h = state[7];
    for (int i = 0; i < 64; ++i) {
      const std::uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
      const std::uint32_t ch = (e & f) ^ ((~e) & g);
      const std::uint32_t t1 = h + S1 + ch + kRound[i] + w[i];
      const std::uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
      const std::uint32_t mj = (a & b) ^ (a & c) ^ (b & c);
      const std::uint32_t t2 = S0 + mj;
      h = g;
      g = f;
      f = e;
      e = d + t1;
      d = c;
      c = b;
      b = a;
      a = t1 + t2;
    }
    state[0] += a; state[1] += b; state[2] += c; state[3] += d;
    state[4] += e; state[5] += f; state[6] += g; state[7] += h;
  }

  std::string finalize(std::uint64_t totalBits, std::vector<std::uint8_t>& buf) {
    buf.push_back(0x80);
    while (buf.size() % 64 != 56) buf.push_back(0x00);
    for (int i = 7; i >= 0; --i) {
      buf.push_back(static_cast<std::uint8_t>((totalBits >> (i * 8)) & 0xff));
    }
    for (std::size_t i = 0; i < buf.size(); i += 64) {
      transform(buf.data() + i);
    }
    std::ostringstream os;
    os << std::hex << std::setfill('0');
    for (auto v : state) {
      os << std::setw(8) << v;
    }
    return os.str();
  }

  std::string digest(const std::string& msg) {
    std::vector<std::uint8_t> buf(msg.begin(), msg.end());
    return finalize(static_cast<std::uint64_t>(msg.size()) * 8, buf);
  }
};

std::string toHex(const std::vector<std::uint8_t>& bytes) {
  std::ostringstream os;
  os << std::hex << std::setfill('0');
  for (auto b : bytes) {
    os << std::setw(2) << static_cast<int>(b);
  }
  return os.str();
}

std::vector<std::uint8_t> randomBytes(std::size_t n) {
  static thread_local std::mt19937_64 rng{std::random_device{}()};
  std::uniform_int_distribution<int> dist(0, 255);
  std::vector<std::uint8_t> out;
  out.reserve(n);
  for (std::size_t i = 0; i < n; ++i) {
    out.push_back(static_cast<std::uint8_t>(dist(rng)));
  }
  return out;
}

}  // namespace

std::string PasswordHasher::hash(const std::string& plaintext,
                                 const std::string& salt) const {
  if (salt.empty()) {
    return {};
  }
  Sha256 ctx;
  // Two-pass design: salt || plaintext, then a re-hash to make length
  // extension attacks less convenient.
  const std::string first = salt + ":" + plaintext;
  const std::string mid = ctx.digest(first);
  return ctx.digest(mid + ":" + salt);
}

std::string PasswordHasher::generateSalt() const {
  return toHex(randomBytes(kSaltBytes));
}

PasswordHasher::HashedPassword PasswordHasher::hashWithNewSalt(
    const std::string& plaintext) const {
  HashedPassword out;
  out.salt = generateSalt();
  out.hash = hash(plaintext, out.salt);
  return out;
}

}  // namespace lms::security