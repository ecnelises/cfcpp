#include "tools/services.hpp"
#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <time.h>
#ifdef __APPLE__
#include <sys/random.h>
#else
#include <unistd.h>
#endif

namespace cf {
int64_t SystemServices::cpu_ticks() const { return std::clock(); }

std::optional<GuestServices::Time>
SystemServices::clock(Clock kind, bool resolution) const {
  auto id = kind == Clock::Realtime ? CLOCK_REALTIME : CLOCK_MONOTONIC;
  timespec t{};
  if (resolution ? ::clock_getres(id, &t) : ::clock_gettime(id, &t))
    return std::nullopt;
  return Time{t.tv_sec, t.tv_nsec};
}

bool SystemServices::entropy(std::span<char> bytes) const {
  return !::getentropy(bytes.data(), bytes.size());
}

std::optional<std::string> SystemServices::current_zone() const {
  if (auto tz = std::getenv("TZ"))
    return tz;
  std::error_code error;
  auto path = std::filesystem::read_symlink("/etc/localtime", error);
  if (!error) {
    auto zone = path.string();
    if (auto pos = zone.rfind("zoneinfo/"); pos != std::string::npos)
      return zone.substr(pos + 9);
  }
  return std::nullopt;
}

namespace {
void copy_zone(GuestServices::Calendar &t) {
  t.offset = t.fields.tm_gmtoff;
  if (t.fields.tm_zone)
    t.zone = t.fields.tm_zone;
  else
    t.zone.reset();
}
} // namespace

bool SystemServices::local_time(int64_t seconds, Calendar &out) const {
  std::time_t value = seconds;
  if (!::localtime_r(&value, &out.fields))
    return false;
  copy_zone(out);
  return true;
}

std::optional<int64_t> SystemServices::make_time(Calendar &inout) const {
  errno = 0;
  auto seconds = std::mktime(&inout.fields);
  if (seconds == -1 && errno == EOVERFLOW)
    return std::nullopt;
  copy_zone(inout);
  return seconds;
}
} // namespace cf
