#include "ir/vm.hpp"
#include <cerrno>
#include <cstdlib>
#include <ctime>
#include <filesystem>

namespace cf::ir {
std::optional<VM::Value> VM::time_call(const string &name,
                                       const vector<Value> &args) {
  if (name == "clock" && args.empty())
    return std::clock();
  if ((name == "clock_gettime" || name == "clock_getres") && args.size() == 2) {
    // Keep clock ids in the guest ABI. Never interpret a guest-supplied
    // value as a host file descriptor or another process's CPU clock.
    clockid_t clock;
    switch (uint32_t(args[0].bits)) {
    case 0:
      clock = CLOCK_REALTIME;
      break;
    case 1:
      clock = CLOCK_MONOTONIC;
      break;
    default:
      return uint32_t(-1);
    }
    timespec t{};
    int rc = name == "clock_gettime" ? ::clock_gettime(clock, &t)
                                     : ::clock_getres(clock, &t);
    if (!rc && name == "clock_gettime") {
      t.tv_sec += time_offset / 1000000000;
      t.tv_nsec += time_offset % 1000000000;
      if (t.tv_nsec >= 1000000000) {
        ++t.tv_sec;
        t.tv_nsec -= 1000000000;
      }
    }
    if (rc == 0 && (args[1].bits || name == "clock_gettime"))
      put(args[1], pack(t.tv_sec, 8) + pack(t.tv_nsec, 8), {});
    return uint32_t(rc);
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
    if (auto tz = std::getenv("TZ"))
      return zone_name(tz);
    std::error_code error;
    auto path = std::filesystem::read_symlink("/etc/localtime", error);
    if (!error) {
      auto zone = path.string();
      if (auto pos = zone.rfind("zoneinfo/"); pos != string::npos)
        return zone_name(zone.substr(pos + 9));
    }
    return Value(0);
  }

  bool local = name == "localtime_r" && args.size() == 2;
  if (!local && !(name == "mktime" && args.size() == 1))
    return std::nullopt;

  // The guest uses the LP64 struct tm layout. Import only the input
  // fields so uninitialized weekday, day-of-year and padding are ignored.
  Value buffer = local ? args[1] : args[0];
  std::tm t{};
  Value result;
  if (local) {
    std::time_t seconds = int64_t(unpack(args[0], 8));
    if (!::localtime_r(&seconds, &t))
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
    errno = 0;
    auto seconds = std::mktime(&t);
    result = Value(seconds);
    if (seconds == -1 && errno == EOVERFLOW)
      return result;
  }
  string bytes;
  for (int field : {t.tm_sec, t.tm_min, t.tm_hour, t.tm_mday, t.tm_mon,
                    t.tm_year, t.tm_wday, t.tm_yday, t.tm_isdst, 0})
    bytes += pack(field, 4);
  bytes += pack(t.tm_gmtoff, 8);
  put(buffer, bytes, {});
  Value zone;
  if (t.tm_zone)
    zone = zone_name(t.tm_zone);
  buffer.bits += 48;
  put(buffer, pack(zone.bits, 8), zone.origin);
  return result;
}
} // namespace cf::ir
