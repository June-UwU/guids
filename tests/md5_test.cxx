#include "../src/md5.hpp"
#include <gtest/gtest.h>

TEST(md, generate) {

  std::string string = "";
  md5_hash hash = generate_md5_hash(string);
  EXPECT_EQ(to_hex_string(hash), "d41d8cd98f00b204e9800998ecf8427e");

  // Test case 2
  string = "a";
  hash = generate_md5_hash(string);
  EXPECT_EQ(to_hex_string(hash), "0cc175b9c0f1b6a831c399e269772661");

  // Test case 3
  string = "abc";
  hash = generate_md5_hash(string);
  EXPECT_EQ(to_hex_string(hash), "900150983cd24fb0d6963f7d28e17f72");

  // Test case 4
  string = "message digest";
  hash = generate_md5_hash(string);
  EXPECT_EQ(to_hex_string(hash), "f96b697d7cb7938d525a2f31aaf161d0");

  // Test case 5
  string = "abcdefghijklmnopqrstuvwxyz";
  hash = generate_md5_hash(string);
  EXPECT_EQ(to_hex_string(hash), "c3fcd3d76192e4007dfb496cca67e13b");

  // Test case 6
  string = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
  hash = generate_md5_hash(string);
  EXPECT_EQ(to_hex_string(hash), "d174ab98d277d9f5a5611c2c9f419d9f");

  // Test case 7
  string = "1234567890123456789012345678901234567890123456789012345678901234567"
           "8901234567890";
  hash = generate_md5_hash(string);
  EXPECT_EQ(to_hex_string(hash), "57edf4a22be3c955ac49da2e2107b67a");
}
