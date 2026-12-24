/* cf-test
purpose = "Treat an incomplete prefix as a leading zero and restore the original pointer on failure."
clauses = ["cinttypes.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <cinttypes>
int main() {
  char *end;
  const char *empty = " \t--1";
  errno = 0;
  if (std::strtoimax(empty, &end, 0) || end != empty || errno)
    return 1;
  if (std::strtoimax(" -0x!", &end, 0) || *end != 'x')
    return 2;
  if (std::strtoumax(" -1", &end, 8) != UINTMAX_MAX || *end)
    return 3;
  if (std::strtoimax("012!", &end, 0) != 10 || *end != '!')
    return 4;
  return std::strtoimax("16", &end, 36);
}
