#pragma once
#include "guid.hpp"
#include <string>
#include <vector>

uuid<uuid_version::version_3> generate_uuid(const std::string &message);
uuid<uuid_version::version_3> generate_uuid(const std::vector<int8_t> &data);
