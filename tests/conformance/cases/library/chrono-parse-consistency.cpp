/* cf-test
purpose = "Repeated fields, alternate representations and ISO week numbers must agree."
clauses = ["time.parse", "time.cal.ymd.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

bool rejects(const char *input, const char *fmt) {
  std::istringstream s(input);
  auto d = year(2000) / 1 / 1;
  s >> parse(fmt, d);
  return s.fail() && d == year(2000) / 1 / 1;
}
int main() {
  if (!rejects("2022-09-31", "%F") || !rejects("2023-02-29", "%F"))
    return 1;
  if (!rejects("2021-01-01 Thu", "%F %a") || !rejects("2021-01-01 02", "%F %m"))
    return 2;
  if (!rejects("2021-W53-7", "%G-W%V-%u") ||
      !rejects("2021-W01-0", "%G-W%V-%u"))
    return 3;
  if (!rejects("2024-11-25 329", "%F %j") || !rejects("2021 00 0", "%Y %U %w"))
    return 4;
  return rejects("22-01", "%y-%m") ? 42 : 5;
}
