/* cf-test
purpose = "Normalize negative fields, carry into a new year and support century rules."
clauses = ["ctime.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <time.h>
static_assert(__STDC_VERSION_TIME_H__ == 202311L);
int main() {
  tm z{};
  z.tm_year = 101;
  z.tm_mon = -1;
  z.tm_mday = 32;
  z.tm_hour = -1;
  z.tm_min = 60;
  z.tm_sec = -1;
  if (timegm(&z) != 978307199 || z.tm_year != 100 || z.tm_mon != 11 ||
      z.tm_mday != 31 || z.tm_sec != 59 || z.tm_yday != 365)
    return 1;
  z = {};
  z.tm_year = 0;
  z.tm_mon = 1;
  z.tm_mday = 29;
  timegm(&z);
  if (z.tm_mon != 2 || z.tm_mday != 1 || z.tm_yday != 59)
    return 2;
  timespec unit;
  if (timespec_getres(&unit, TIME_UTC) != TIME_UTC || unit.tv_nsec <= 0 ||
      timespec_getres(&unit, 0))
    return 3;
  return 42;
}
