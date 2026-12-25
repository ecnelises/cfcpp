#include "base/services.hpp"
#include <chrono>
#include <limits>

namespace cf {
const GuestServices &GuestServices::fixed() {
  static const GuestServices services;
  return services;
}

namespace {
constexpr int64_t floor_div(int64_t n, int64_t d) {
  return n / d - (n % d < 0);
}
// Convert in a 400-year Gregorian period starting on 1970-01-01. This keeps
// chrono::year in range even when tm_year is near the limits of int.
constexpr int64_t cycle_days = 146097, cycle_months = 400 * 12;
} // namespace

bool GuestServices::local_time(int64_t timestamp, Calendar &out) const {
  using namespace std::chrono;
  auto whole = floor_div(timestamp, 86400);
  auto periods = floor_div(whole, cycle_days);
  sys_days date{days{whole - periods * cycle_days}};
  year_month_day ymd{date};
  auto offset = int(ymd.year()) - 1900 + periods * 400;
  if (offset < std::numeric_limits<int>::min() ||
      offset > std::numeric_limits<int>::max())
    return false;
  int time = int(timestamp % 86400);
  if (time < 0)
    time += 86400;
  auto &t = out.fields;
  t = {};
  t.tm_year = int(offset);
  t.tm_mon = int(unsigned(ymd.month())) - 1;
  t.tm_mday = int(unsigned(ymd.day()));
  t.tm_yday = int((date - sys_days{ymd.year() / January / 1}).count());
  t.tm_wday = int(weekday{date}.c_encoding());
  t.tm_hour = time / 3600;
  t.tm_min = time / 60 % 60;
  t.tm_sec = time % 60;
  out.zone = "UTC";
  out.offset = 0;
  return true;
}

std::optional<int64_t> GuestServices::make_time(Calendar &inout) const {
  using namespace std::chrono;
  auto &t = inout.fields;
  auto months = (int64_t(t.tm_year) - 70) * 12 + t.tm_mon;
  auto periods = floor_div(months, cycle_months);
  int rest = int(months - periods * cycle_months);
  sys_days start{year{1970 + rest / 12} / (rest % 12 + 1) / 1};
  auto whole =
      periods * cycle_days + start.time_since_epoch().count() + t.tm_mday - 1;
  auto result = whole * 86400 + int64_t(t.tm_hour) * 3600 +
                int64_t(t.tm_min) * 60 + t.tm_sec;
  if (!GuestServices::local_time(result, inout))
    return std::nullopt;
  return result;
}
} // namespace cf
