#include "version1.hpp"
#include "guid.hpp"
#include <gtest/gtest.h>
#include <set>

TEST(version_1, generate_not_null) {
  for (int i = 0; i < 1000; i++) {
    uuid<uuid_version::version_1> id = generate_uuid();
    EXPECT_NE(id, NULL_UUID);
  }
}

TEST(version_1, version_and_variant_bits) {
  uuid<uuid_version::version_1> id = generate_uuid();
  int version = (id.time_hi_and_version >> 12) & 0xF;
  EXPECT_EQ(version, 1);
  int variant = (id.clock_seq_hi_and_reserved >> 6) & 0x3;
  EXPECT_EQ(variant, 2);
}

TEST(version_1, uniqueness) {
  std::set<std::string> seen;
  for (int i = 0; i < 100000; i++) {
    uuid<uuid_version::version_1> id = generate_uuid();
    std::string hex = to_string(id);
    EXPECT_TRUE(seen.insert(hex).second);
  }
}

TEST(version_1, monotonic_time) {
  uuid<uuid_version::version_1> id1 = generate_uuid();
  uuid<uuid_version::version_1> id2 = generate_uuid();
  EXPECT_LT(id1.time_low, id2.time_low);
}
