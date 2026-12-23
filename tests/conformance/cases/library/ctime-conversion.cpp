/* cf-test
purpose = "Normalize out-of-range month days and preserve the pre-epoch second."
clauses = ["ctime.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <ctime>
int main() {
  std::time_t t = -1;
  std::tm z{};
  if (!std::gmtime_r(&t, &z) || z.tm_year != 69 || z.tm_mon != 11 ||
      z.tm_mday != 31 || z.tm_hour != 23 || z.tm_yday != 364 || z.tm_wday != 3)
    return 1;
  if (std::timegm(&z) != -1 || z.tm_sec != 59)
    return 2;
  z = {};
  z.tm_year = 100;
  z.tm_mon = 2;
  z.tm_mday = 0;
  if (std::timegm(&z) != 951782400 || z.tm_yday != 59 || z.tm_mday != 29)
    return 3;
  if (std::difftime(-3, 42) != -45 || std::difftime(42, -3) != 45)
    return 4;
  return 42;
}
