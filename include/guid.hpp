#pragma once
#include <array>
#include <compare>
#include <cstdint>
#include <cstring>
#include <format>
#include <iostream>

// 1. Define supported UUID versions
enum class uuid_version {
  version_1 = 0x1, // Time-based
  version_3 = 0x3, // MD5 Based guid
  version_4 = 0x4, // Random-based
  version_7 = 0x7  // Time-ordered (Epoch timestamp)
};

// 2. Base template (Primary template)
template <uuid_version version_param> struct uuid;

// Helper to convert any version of uuid into a standard hypenated string
// representation
template <uuid_version V>
[[nodiscard]] std::string to_string(const uuid<V> &u) {
  auto b = to_bytes(u);
  return std::format("{:02x}{:02x}{:02x}{:02x}-{:02x}{:02x}-{:02x}{:02x}-{:02x}"
                     "{:02x}-{:02x}{:02x}{:02x}{:02x}{:02x}{:02x}",
                     b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8], b[9],
                     b[10], b[11], b[12], b[13], b[14], b[15]);
}

// Global Stream Operator Overload for std::ostream
template <uuid_version V>
std::ostream &operator<<(std::ostream &os, const uuid<V> &u) {
  return os << to_string(u);
}

// Helper to extract a uniform 16-byte array for binary comparison
template <uuid_version V>
[[nodiscard]] constexpr std::array<uint8_t, 16>
to_bytes(const uuid<V> &u) noexcept {
  std::array<uint8_t, 16> buffer{};
  if constexpr (V == uuid_version::version_1) {
    // Big-endian serialization for accurate time comparisons
    buffer[0] = static_cast<uint8_t>(u.time_low >> 24);
    buffer[1] = static_cast<uint8_t>(u.time_low >> 16);
    buffer[2] = static_cast<uint8_t>(u.time_low >> 8);
    buffer[3] = static_cast<uint8_t>(u.time_low);
    buffer[4] = static_cast<uint8_t>(u.time_mid >> 8);
    buffer[5] = static_cast<uint8_t>(u.time_mid);
    buffer[6] = static_cast<uint8_t>(u.time_hi_and_version >> 8);
    buffer[7] = static_cast<uint8_t>(u.time_hi_and_version);
    buffer[8] = u.clock_seq_hi_and_reserved;
    buffer[9] = u.clock_seq_low;
    std::memcpy(buffer.data() + 10, u.node.data(), 6);
  } else if constexpr (V == uuid_version::version_3) {
    buffer[0] = static_cast<uint8_t>(u.md5_high >> 24);
    buffer[1] = static_cast<uint8_t>(u.md5_high >> 16);
    buffer[2] = static_cast<uint8_t>(u.md5_high >> 8);
    buffer[3] = static_cast<uint8_t>(u.md5_high);
    buffer[4] = static_cast<uint8_t>(u.md5_high_tail >> 8);
    buffer[5] = static_cast<uint8_t>(u.md5_high_tail);
    buffer[6] = static_cast<uint8_t>(u.md5_mid_and_version >> 8);
    buffer[7] = static_cast<uint8_t>(u.md5_mid_and_version);
    buffer[8] = static_cast<uint8_t>(u.md5_low_and_variant >> 24);
    buffer[9] = static_cast<uint8_t>(u.md5_low_and_variant >> 16);
    buffer[10] = static_cast<uint8_t>(u.md5_low_and_variant >> 8);
    buffer[11] = static_cast<uint8_t>(u.md5_low_and_variant);
    buffer[12] = static_cast<uint8_t>(u.md5_low >> 24);
    buffer[13] = static_cast<uint8_t>(u.md5_low >> 16);
    buffer[14] = static_cast<uint8_t>(u.md5_low >> 8);
    buffer[15] = static_cast<uint8_t>(u.md5_low);
  } else if constexpr (V == uuid_version::version_4) {
    buffer = u.bytes;
  } else if constexpr (V == uuid_version::version_7) {
    std::memcpy(buffer.data(), u.unix_ts_ms.data(), 6);
    buffer[6] = static_cast<uint8_t>(u.rand_a_and_version >> 8);
    buffer[7] = static_cast<uint8_t>(u.rand_a_and_version);
    std::memcpy(buffer.data() + 8, u.rand_b.data(), 8);
  }
  return buffer;
}

template <uuid_version V> struct std::hash<uuid<V>> {
  std::size_t operator()(const uuid<V> &u) const noexcept {
    auto bytes = to_bytes(u);
    std::size_t hash_val = 14695981039346656037ULL;
    for (uint8_t byte : bytes) {
      hash_val ^= byte;
      hash_val *= 1099511628211ULL;
    }
    return hash_val;
  }
};

// Specialization for Version 1 (Time-based)
template <> struct uuid<uuid_version::version_1> {
  uint32_t time_low{};
  uint16_t time_mid{};
  uint16_t time_hi_and_version{};
  uint8_t clock_seq_hi_and_reserved{};
  uint8_t clock_seq_low{};
  std::array<uint8_t, 6> node{};

  static constexpr uuid_version current_version = uuid_version::version_1;

  template <uuid_version OtherV>
  auto operator<=>(const uuid<OtherV> &other) const noexcept {
    return to_bytes(*this) <=> to_bytes(other);
  }

  template <uuid_version OtherV>
  bool operator==(const uuid<OtherV> &other) const noexcept {
    return to_bytes(*this) == to_bytes(other);
  }
};

template <> struct uuid<uuid_version::version_3> {
  uint32_t md5_high;
  uint16_t md5_high_tail;
  uint16_t md5_mid_and_version;
  uint32_t md5_low_and_variant;
  uint32_t md5_low;

  static constexpr uuid_version current_version = uuid_version::version_3;

  template <uuid_version OtherV>
  auto operator<=>(const uuid<OtherV> &other) const noexcept {
    return to_bytes(*this) <=> to_bytes(other);
  }

  template <uuid_version OtherV>
  bool operator==(const uuid<OtherV> &other) const noexcept {
    return to_bytes(*this) == to_bytes(other);
  }
};

// Specialization for Version 4 (Fully Random)
template <> struct uuid<uuid_version::version_4> {
  std::array<uint8_t, 16> bytes{};

  static constexpr uuid_version current_version = uuid_version::version_4;

  template <uuid_version OtherV>
  auto operator<=>(const uuid<OtherV> &other) const noexcept {
    return to_bytes(*this) <=> to_bytes(other);
  }

  template <uuid_version OtherV>
  bool operator==(const uuid<OtherV> &other) const noexcept {
    return to_bytes(*this) == to_bytes(other);
  }
};

// Specialization for Version 7 (Unix Epoch Timestamp)
template <> struct uuid<uuid_version::version_7> {
  std::array<uint8_t, 6> unix_ts_ms{};
  uint16_t rand_a_and_version{};
  std::array<uint8_t, 8> rand_b{};

  static constexpr uuid_version current_version = uuid_version::version_7;

  template <uuid_version OtherV>
  auto operator<=>(const uuid<OtherV> &other) const noexcept {
    return to_bytes(*this) <=> to_bytes(other);
  }

  template <uuid_version OtherV>
  bool operator==(const uuid<OtherV> &other) const noexcept {
    return to_bytes(*this) == to_bytes(other);
  }
};

inline constexpr auto NULL_UUID = uuid<uuid_version::version_4>{};
