#include "version3.hpp"
#include "md5.hpp"
#include <bit>

constexpr const uint32_t pack_32_bit_hash(md5_hash hash, uint32_t start) {
  uint32_t value{};
  if constexpr (std::endian::native == std::endian::big) {
    value |= static_cast<uint32_t>(hash[start]) << 24;
    value |= static_cast<uint32_t>(hash[start + 1]) << 16;
    value |= static_cast<uint32_t>(hash[start + 2]) << 8;
    value |= static_cast<uint32_t>(hash[start + 3]);
  } else {
    value |= static_cast<uint32_t>(hash[start]) << 24;
    value |= static_cast<uint32_t>(hash[start - 1]) << 16;
    value |= static_cast<uint32_t>(hash[start - 2]) << 8;
    value |= static_cast<uint32_t>(hash[start - 3]);
  }

  return value;
}

constexpr const uint16_t pack_16_bit_hash(md5_hash hash, uint32_t start) {
  uint16_t value{};
  if constexpr (std::endian::native == std::endian::big) {
    value |= static_cast<uint16_t>(hash[start]) << 8;
    value |= static_cast<uint16_t>(hash[start + 1]);
  } else {
    value |= static_cast<uint16_t>(hash[start]) << 8;
    value |= static_cast<uint16_t>(hash[start - 1]);
  }

  return value;
}

uuid<uuid_version::version_3> generate_uuid(const std::string &message) {
  md5_hash hash = generate_md5_hash(message);
  uuid<uuid_version::version_3> uuid{};

  if constexpr (std::endian::native == std::endian::big) {
    uuid.md5_high = pack_32_bit_hash(hash, 0);
    uuid.md5_high_tail = pack_16_bit_hash(hash, 4);
    uuid.md5_mid_and_version = pack_16_bit_hash(hash, 6);
    uuid.md5_low_and_variant = pack_32_bit_hash(hash, 8);
    uuid.md5_low = pack_32_bit_hash(hash, 12);
  } else {
    uuid.md5_high = pack_32_bit_hash(hash, 15);
    uuid.md5_high_tail = pack_16_bit_hash(hash, 11);
    uuid.md5_mid_and_version = pack_16_bit_hash(hash, 9);
    uuid.md5_low_and_variant = pack_32_bit_hash(hash, 7);
    uuid.md5_low = pack_32_bit_hash(hash, 3);
  }

  uuid.md5_mid_and_version &= 0x0FFF;
  uuid.md5_mid_and_version &= static_cast<uint16_t>(0x3) << 12;

  uuid.md5_low_and_variant &= 0x0FFFFFFF;
  uuid.md5_low_and_variant &= static_cast<uint32_t>(0x2) << 30;

  return uuid;
}

uuid<uuid_version::version_3>
generate_uuid(const std::vector<int8_t> &message) {
  md5_hash hash = generate_md5_hash(message);
  uuid<uuid_version::version_3> uuid{};

  if constexpr (std::endian::native == std::endian::big) {
    uuid.md5_high = pack_32_bit_hash(hash, 0);
    uuid.md5_high_tail = pack_16_bit_hash(hash, 4);
    uuid.md5_mid_and_version = pack_16_bit_hash(hash, 6);
    uuid.md5_low_and_variant = pack_32_bit_hash(hash, 8);
    uuid.md5_low = pack_32_bit_hash(hash, 12);
  } else {
    uuid.md5_high = pack_32_bit_hash(hash, 15);
    uuid.md5_high_tail = pack_16_bit_hash(hash, 11);
    uuid.md5_mid_and_version = pack_16_bit_hash(hash, 9);
    uuid.md5_low_and_variant = pack_32_bit_hash(hash, 7);
    uuid.md5_low = pack_32_bit_hash(hash, 3);
  }

  uuid.md5_mid_and_version &= 0x0FFF;
  uuid.md5_mid_and_version &= static_cast<uint16_t>(0x3) << 12;

  uuid.md5_low_and_variant &= 0x0FFFFFFF;
  uuid.md5_low_and_variant &= static_cast<uint32_t>(0x2) << 30;

  return uuid;
}
