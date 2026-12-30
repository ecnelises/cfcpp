/* cf-test
purpose = "Call a function returning a calendar record by value through a pointer spelled with C and C++ types."
clauses = ["ctime.syn", "expr.call"]
mode = "run"
result = 42
*/
#include <ctime>
#include <time.h>
std::tm shift(struct tm t) {
  ++t.tm_min;
  return t;
}
int main() {
  tm (*p)(std::tm) = shift;
  std::tm t{};
  t.tm_min = 41;
  return p(t).tm_min;
}
