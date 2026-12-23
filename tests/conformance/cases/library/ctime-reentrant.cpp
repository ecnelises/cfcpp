/* cf-test
purpose = "Round trip local broken-down time and query monotonic resolution."
clauses = ["ctime.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <ctime>
int main() {
  std::time_t t = 1000000000;
  auto v = std::localtime(&t);
  if (!v || v->tm_year != 101 || v->tm_mon != 8)
    return 1;
  if (std::mktime(v) != t)
    return 2;
  std::tm b{};
  if (std::localtime_r(&t, &b) != &b || std::mktime(&b) != t)
    return 3;
  std::timespec spec{};
  if (!std::timespec_get(&spec, TIME_UTC) || spec.tv_sec < 1000000000)
    return 4;
  if (std::timespec_getres(&spec, TIME_MONOTONIC) != TIME_MONOTONIC ||
      spec.tv_nsec <= 0)
    return 5;
  return 42;
}
