/* cf-test
purpose = "Resolve separate calendar and timestamp overloads across the two headers."
clauses = ["ctime.syn", "over.match"]
mode = "run"
result = 42
*/
#include <time.h>
#include <ctime>
static int f(tm t) { return t.tm_sec; }
static int f(std::timespec s) { return int(s.tv_sec); }
int main() {
  std::tm t{};
  t.tm_sec = 4;
  timespec s{38, 0};
  return f(t) + f(s);
}
