#include "ir/vm.hpp"

namespace cf::ir {
std::optional<VM::Value> VM::time_call(const string &name,
                                       const vector<Value> &args) {
  if (name == "clock" && args.empty())
    return services.cpu_ticks();
  if ((name == "clock_gettime" || name == "clock_getres") && args.size() == 2) {
    // Keep clock ids in the guest ABI. Never interpret a guest-supplied
    // value as a host file descriptor or another process's CPU clock.
    auto id = uint32_t(args[0].bits);
    bool monotonic = id == (mod.target.os == Target::Darwin ? 6u : 1u);
    if (id && !monotonic)
      return uint32_t(-1);
    using enum GuestServices::Clock;
    bool resolution = name == "clock_getres";
    auto t = services.clock(monotonic ? Monotonic : Realtime, resolution);
    if (!t || t->nanoseconds < 0 || t->nanoseconds >= 1000000000)
      return uint32_t(-1);
    if (!resolution) {
      auto ns = t->nanoseconds + time_offset % 1000000000;
      t->seconds = int64_t(uint64_t(t->seconds) + time_offset / 1000000000 +
                           ns / 1000000000);
      t->nanoseconds = ns % 1000000000;
    }
    if (args[1].bits || !resolution)
      put(args[1], pack(t->seconds, 8) + pack(t->nanoseconds, 8), {});
    return 0;
  }

  // Copy time zone strings into read-only guest storage and retain
  // their provenance on subsequent calls.
  auto zone_name = [&](const string &text) {
    auto &p = zone_names[text];
    if (!p.bits) {
      p = alloc(text.size() + 1, Static, true, false);
      memory.at(p.bits).bytes.replace(0, text.size(), text);
    }
    return p;
  };
  // The guest can only request the configured zone. Neither an
  // environment variable name nor a path comes from the program.
  if (name == "__cf_current_zone" && args.empty()) {
    if (auto zone = services.current_zone())
      return zone_name(*zone);
    return Value(0);
  }

  bool local = name == "localtime_r" && args.size() == 2;
  if (!local && !(name == "mktime" && args.size() == 1))
    return std::nullopt;

  // The guest uses the LP64 struct tm layout. Import only the input
  // fields so uninitialized weekday, day-of-year and padding are ignored.
  Value buffer = local ? args[1] : args[0];
  GuestServices::Calendar calendar;
  auto &t = calendar.fields;
  Value result;
  if (local) {
    if (!services.local_time(int64_t(unpack(args[0], 8)), calendar))
      return Value(0);
    result = buffer;
  } else {
    auto field = [&](int i) {
      auto p = buffer;
      p.bits += 4 * i;
      return int32_t(unpack(p, 4));
    };
    t.tm_sec = field(0);
    t.tm_min = field(1);
    t.tm_hour = field(2);
    t.tm_mday = field(3);
    t.tm_mon = field(4);
    t.tm_year = field(5);
    t.tm_isdst = field(8);
    auto seconds = services.make_time(calendar);
    if (!seconds)
      return Value(-1);
    result = Value(*seconds);
  }
  string bytes;
  for (int field : {t.tm_sec, t.tm_min, t.tm_hour, t.tm_mday, t.tm_mon,
                    t.tm_year, t.tm_wday, t.tm_yday, t.tm_isdst, 0})
    bytes += pack(field, 4);
  bytes += pack(calendar.offset, 8);
  put(buffer, bytes, {});
  Value zone;
  if (calendar.zone)
    zone = zone_name(*calendar.zone);
  buffer.bits += 48;
  put(buffer, pack(zone.bits, 8), zone.origin);
  return result;
}
} // namespace cf::ir
