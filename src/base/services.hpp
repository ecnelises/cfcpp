#pragma once
#include <cstdint>
#include <ctime>
#include <optional>
#include <span>
#include <string>

namespace cf {
// Runtime inputs for one VM. The default is a fixed UTC clock, with no
// entropy source. Virtual sleeps are added by the VM, not the provider.
class GuestServices {
public:
  enum class Clock { Realtime, Monotonic };
  struct Time {
    int64_t seconds, nanoseconds;
  };
  struct Calendar {
    std::tm fields{};
    int64_t offset = 0;
    std::optional<std::string> zone;
  };
  virtual ~GuestServices() = default;
  static const GuestServices &fixed();
  virtual int64_t cpu_ticks() const { return 0; }
  virtual std::optional<Time> clock(Clock, bool resolution) const {
    return Time{0, resolution ? 1 : 0};
  }
  virtual bool entropy(std::span<char> bytes) const { return bytes.empty(); }
  virtual std::optional<std::string> current_zone() const { return "Etc/UTC"; }
  virtual bool local_time(int64_t seconds, Calendar &out) const;
  virtual std::optional<int64_t> make_time(Calendar &inout) const;
};
} // namespace cf
