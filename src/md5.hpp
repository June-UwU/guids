#pragma once
#include <array>
#include <stdint.h>
#include <string>
#include <vector>

using md5_hash = std::array<int8_t, 16>;

md5_hash generate_md5_hash(const std::vector<int8_t>& data);
md5_hash generate_md5_hash(const std::string& str);
std::string to_hex_string(const md5_hash &hash);
