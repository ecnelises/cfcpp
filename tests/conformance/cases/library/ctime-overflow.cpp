/* cf-test
purpose = "Check year range before converting extreme counts and report invalid calendars."
clauses = ["ctime.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <ctime>
#include <limits>
int main() {
  auto n = std::numeric_limits<std::time_t>::max();
  errno = 0;
  if (std::gmtime(&n) || errno != EOVERFLOW)
    return 1;
  if (std::difftime(n, n - 42) != 42 || std::difftime(n - 42, n) != -42)
    return 2;
  n = std::numeric_limits<std::time_t>::min();
  return std::gmtime(&n) == nullptr ? 42 : 3;
}
