#include "version1.hpp"
#include <gtest/gtest.h>
#include <iostream>

TEST(version_1, generate) {
  for (int i = 0; i < 10000; i++) {
    uuid<uuid_version::version_1> id = generate_uuid();
    EXPECT_NE(id, NULL_UUID);
  }
}
