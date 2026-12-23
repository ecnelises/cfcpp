/* cf-test
purpose = "Read the current time and reject unsupported time bases."
clauses = ["ctime.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <ctime>
static_assert(CLOCKS_PER_SEC > 0);
int main() {
  std::time_t t;
  if (std::time(&t) != t || t < 1000000000)
    return 1;
  std::timespec s;
  if (std::timespec_get(&s, TIME_UTC) != TIME_UTC || s.tv_sec < 1000000000 ||
      s.tv_nsec < 0 || s.tv_nsec >= 1000000000)
    return 2;
  if (std::timespec_get(&s, 0) != 0 || std::clock() == std::clock_t(-1))
    return 3;
  return std::difftime(100, -42) == 142 ? 42 : 1;
}
