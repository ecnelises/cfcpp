#include "tools/services.hpp"
#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <time.h>
#ifdef _WIN32
#include <chrono>
#include <windows.h>

#include <bcrypt.h>
#elif defined(__APPLE__)
#include <sys/random.h>
#else
#include <unistd.h>
#endif

namespace cf {
#ifdef _WIN32
int64_t SystemServices::cpu_ticks() const {
  FILETIME start, end, kernel, user;
  if (!GetProcessTimes(GetCurrentProcess(), &start, &end, &kernel, &user))
    return -1;
  auto ticks = [](FILETIME t) {
    return uint64_t(t.dwHighDateTime) << 32 | t.dwLowDateTime;
  };
  // The LP64 VM measures CPU time in microseconds.
  return int64_t((ticks(kernel) + ticks(user)) / 10);
}

std::optional<GuestServices::Time>
SystemServices::clock(Clock kind, bool resolution) const {
  using namespace std::chrono;
  if (resolution) {
    if (kind == Clock::Realtime)
      return Time{0, 100};
    LARGE_INTEGER frequency;
    if (!QueryPerformanceFrequency(&frequency) || frequency.QuadPart <= 0)
      return std::nullopt;
    return Time{0, 1 + 999999999 / frequency.QuadPart};
  }
  auto ns =
      kind == Clock::Realtime
          ? duration_cast<nanoseconds>(system_clock::now().time_since_epoch())
          : duration_cast<nanoseconds>(steady_clock::now().time_since_epoch());
  auto sec = floor<seconds>(ns);
  return Time{sec.count(), (ns - sec).count()};
}

bool SystemServices::entropy(std::span<char> bytes) const {
  return bytes.empty() ||
         (bytes.size() <= ULONG_MAX &&
          BCryptGenRandom(nullptr, reinterpret_cast<PUCHAR>(bytes.data()),
                          ULONG(bytes.size()),
                          BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0);
}

std::optional<std::string> SystemServices::current_zone() const {
  if (auto tz = std::getenv("TZ"))
    return tz;
#if __cpp_lib_chrono >= 201907L
  try {
    return std::string(std::chrono::current_zone()->name());
  } catch (const std::runtime_error &) {
    // Windows installations without the time zone database.
  }
#endif
  return std::nullopt;
}

namespace {
void copy_zone(GuestServices::Calendar &t) {
  long west = 0, bias = 0;
  _get_timezone(&west);
  bool daylight = t.fields.tm_isdst > 0;
  if (daylight)
    _get_dstbias(&bias);
  t.offset = -int64_t(west) - bias;
  char name[128];
  size_t length;
  if (!_get_tzname(&length, name, sizeof(name), daylight) && length > 1)
    t.zone = name;
  else
    t.zone.reset();
}
} // namespace
#else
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
#endif

bool SystemServices::local_time(int64_t seconds, Calendar &out) const {
  std::time_t value = seconds;
#ifdef _WIN32
  if (value < 0 || ::localtime_s(&out.fields, &value))
#else
  if (!::localtime_r(&value, &out.fields))
#endif
    return false;
  copy_zone(out);
  return true;
}

std::optional<int64_t> SystemServices::make_time(Calendar &inout) const {
  errno = 0;
  auto seconds = std::mktime(&inout.fields);
  if (seconds == -1 && (errno == EOVERFLOW || errno == EINVAL))
    return std::nullopt;
  copy_zone(inout);
  return seconds;
}
} // namespace cf
