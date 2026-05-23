#include "version1.hpp"
#include "gregorian_time.hpp"

uuid<uuid_version::version_1> generate_uuid(void) {
  uint64_t time_stamp = get_uuid_gregorian_timestamp();
  uuid<uuid_version::version_1> uuid{};
  uint64_t scratch = 0;
  
  uuid.time_low = time_stamp & TIME_LOW_MASK;
  uuid.time_mid = ((time_stamp & TIME_MID_MASK) >>  TIME_MID_SHIFT);
  uuid.time_hi_and_version = ((time_stamp & TIME_HIGH_MASK) >> TIME_HIGH_SHIFT);
  uuid.time_hi_and_version = (uuid.time_hi_and_version & 0x0FFF) | (0x1 << 12);

  uint16_t clock_seq = get_next_clock_seq(time_stamp);
  uuid.clock_seq_hi_and_reserved = ((clock_seq >> 8) & 0x3F) | 0x80;
  uuid.clock_seq_low = clock_seq & 0xFF;

  uuid.node = get_node_value();
  
  return uuid;
}
