#pragma once
#include <array>
#include <stdint.h>

constexpr const uint32_t TIME_MID_SHIFT = 32;
constexpr const uint32_t TIME_HIGH_SHIFT = 52;
constexpr const uint32_t TIME_LOW_MASK = ~(0x0);
constexpr const uint64_t TIME_MID_MASK = (0xFFFFULL << TIME_MID_SHIFT);
constexpr const uint64_t TIME_HIGH_MASK = (0x0FFFULL << TIME_HIGH_SHIFT);
std::array<uint8_t, 6> get_node_value();
uint64_t get_uuid_gregorian_timestamp();
uint16_t get_next_clock_seq(uint64_t current_time_stamp);
