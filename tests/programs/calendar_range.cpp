#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main() {
  int n = -12687428;
  int lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  for (int y = -32767; y <= 32767; ++y) {
    lengths[1] = 28 + (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
    for (int m = 1; m <= 12; ++m)
      for (int d = 1; d <= lengths[m - 1]; ++d, ++n) {
        sys_days dp{days(n)};
        auto expected = year(y) / m / d;
        if (year_month_day(dp) != expected || sys_days(expected) != dp) {
          std::printf("%d %d %d %d\n", n, y, m, d);
          return 1;
        }
      }
  }
  std::printf("%d days ending %d\n", n + 12687428, n - 1);
  return n == 11248738 ? 0 : 1;
}
