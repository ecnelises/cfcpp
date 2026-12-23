#include <chrono>
#include <cstdio>

namespace {
using namespace std::chrono;

// Both anchors are Saturdays. Advance one day at a time using a month
// table, independently of the conversion in the target header.
int cycle(int first, long long anchor) {
  int lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int w = 6;
  int n = 0;
  for (int y = first; y < first + 400; ++y) {
    lengths[1] = 28 + (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
    for (int m = 1; m <= 12; ++m) {
      int end = lengths[m - 1];
      year_month ym = year(y) / m;
      if (unsigned((ym / last).day()) != unsigned(end) || (ym / (end + 1)).ok())
        return 1;
      for (int i = 1; i <= end; ++i) {
        sys_days p{days(anchor + n)};
        auto expected = ym / i;
        if (!expected.ok() || sys_days(expected) != p ||
            year_month_day(p) != expected)
          return 2;
        if (weekday(p).c_encoding() != unsigned(w))
          return 3;
        auto nth = ym / weekday(w)[(i - 1) / 7 + 1];
        if (!nth.ok() || year_month_weekday(p) != nth || sys_days(nth) != p)
          return 4;
        if (i + 7 > end) {
          if (sys_days(ym / weekday(w)[last]) != p)
            return 5;
          if (i <= 28 && (ym / weekday(w)[5]).ok())
            return 6;
        }
        local_days q{days(anchor + n)};
        if (local_days(nth) != q || year_month_day(q) != expected)
          return 7;
        w = (w + 1) % 7;
        ++n;
      }
    }
  }
  return n == 146097 && w == 6 ? 0 : 8;
}
} // namespace

int main() {
  if (int err = cycle(-400, -865625))
    return err;
  if (int err = cycle(2000, 10957))
    return err;
  std::puts("292194 calendar days");
}
