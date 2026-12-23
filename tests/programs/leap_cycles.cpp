#include <chrono>
#include <cstdio>
using namespace std::chrono;

namespace {
// IERS effective dates as calendar fields, independent of the
// seconds-since-epoch table searched by the clock implementation.
constexpr int dates[] = {197207, 197301, 197401, 197501, 197601, 197701, 197801,
                         197901, 198001, 198107, 198207, 198307, 198507, 198801,
                         199001, 199101, 199207, 199307, 199407, 199601, 199707,
                         199901, 200601, 200901, 201207, 201507, 201701};
int check(int i, long long boundary, long long offset) {
  constexpr long long scale = 1000000000;
  long long before = boundary + i * scale;
  auto count = before + offset;
  utc_time<nanoseconds> u{nanoseconds(count)};
  auto info = get_leap_second_info(u);
  bool inserted = offset >= 0 && offset < scale;
  if (info.is_leap_second != inserted ||
      info.elapsed.count() != i + (offset >= 0))
    return 1;
  auto mapped = utc_clock::to_sys(u);
  auto expected = boundary + (offset < 0 ? offset
                              : inserted ? -1
                                         : offset - scale);
  if (mapped.time_since_epoch().count() != expected)
    return 2;
  auto inv = utc_clock::from_sys(mapped);
  if (inv.time_since_epoch().count() != (inserted ? before - 1 : count))
    return 3;
  auto gps = clock_cast<gps_clock>(u);
  auto tai = clock_cast<tai_clock>(gps);
  if (gps.time_since_epoch().count() != count - 315964809 * scale ||
      tai.time_since_epoch().count() != count + 378691210 * scale)
    return 4;
  if (clock_cast<utc_clock>(tai) != u)
    return 5;
  return 0;
}
} // namespace
int main() {
  int n = 0;
  for (int i = 0; i < 27; ++i) {
    int v = dates[i];
    sys_days day = year(v / 100) / (v % 100) / 1;
    long long boundary =
        duration_cast<nanoseconds>(day.time_since_epoch()).count();
    for (int j = -1024; j <= 2048; ++j) {
      long long offset = 1000000000LL * j / 1024;
      for (int delta = -1; delta <= 1; ++delta) {
        if (int e = check(i, boundary, offset + delta)) {
          std::printf("%d %d %d %d\n", i, j, delta, e);
          return e;
        }
        ++n;
      }
    }
  }
  std::printf("%d leap second samples\n", n);
}
