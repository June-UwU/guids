#include "gregorian_time.hpp"
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define CLOCK_SEQ_MASK 0x3FF;

static std::atomic<uint16_t> g_clock_seq = 0;
static std::atomic<uint64_t> g_last_time_stamp = 0;
static std::atomic<int> clock_initialized = 0;

void initialize_clock_sequence() {
  uint16_t random_value{};

  ssize_t bytes_got = getrandom(&random_value, sizeof(random_value), 0);
  if (bytes_got != sizeof(random_value)) {
    random_value = (uint16_t)rand();
  }

  g_clock_seq = random_value & CLOCK_SEQ_MASK;
  clock_initialized = 1;
}

uint16_t get_next_clock_seq(uint64_t current_time_stamp) {
  if (!clock_initialized) {
    initialize_clock_sequence();
  }

  uint64_t prev_time_stamp =
      g_last_time_stamp.exchange(current_time_stamp, std::memory_order_relaxed);

  if (prev_time_stamp != 0 && current_time_stamp <= prev_time_stamp) {
    g_clock_seq = (g_clock_seq.fetch_add(1, std::memory_order_relaxed) + 1) &
                  CLOCK_SEQ_MASK;
  }

  return g_clock_seq;
}

uint64_t get_uuid_gregorian_timestamp() {
  struct timespec ts;

  // CLOCK_REALTIME tracks the official wall-clock time
  clock_gettime(CLOCK_REALTIME, &ts);
  uint64_t uuid_time = (uint64_t)ts.tv_sec * 10000000;
  uuid_time += (uint64_t)ts.tv_nsec / 100;
  uuid_time += 0x01B21DD213814000ULL;

  return uuid_time & 0x0FFFFFFFFFFFFFFFULL;
}

inline std::array<uint8_t, 6> get_random_node() {
  std::array<uint8_t, 6> node_array{};
  ssize_t bytes_read = getrandom(node_array.data(), 6, 0);

  // Final sanity fallback: If even kernel entropy fails (rare), use basic time
  // seed
  if (bytes_read < 6) {
    uint64_t seed = clock();
    for (size_t i = 0; i < 6; ++i) {
      node_array[i] = static_cast<uint8_t>((seed >> (i * 8)) & 0xFF);
    }
  }
  node_array[0] |= 0x01;
  return node_array;
}

#if defined(NODE_USE_RANDOM)
std::array<uint8_t, 6> get_node_value() { return get_random_node(); }
#else
std::array<uint8_t, 6> get_node_value() {
  std::array<uint8_t, 6> node_array{};
  bool hardware_success = false;

  // 1. Try to get the hardware MAC address via Linux ioctl
  int fd = socket(AF_INET, SOCK_DGRAM, 0);
  if (fd >= 0) {
    struct ifreq ifr;
    std::strncpy(ifr.ifr_name, "eth0", IFNAMSIZ - 1);

    if (ioctl(fd, SIOCGIFHWADDR, &ifr) >= 0) {
      std::memcpy(node_array.data(), ifr.ifr_hwaddr.sa_data, 6);
      hardware_success = true;
    }
    close(fd);
  }

  // FALLBACK: Pull 6 bytes directly from the Linux kernel entropy pool
  if (false == hardware_success) {
    return get_random_node();
  }

  return node_array;
}
#endif
