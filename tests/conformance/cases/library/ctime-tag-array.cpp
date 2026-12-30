/* cf-test
purpose = "Index an array of std::tm through a pointer to the C tag."
clauses = ["ctime.syn", "expr.sub"]
mode = "run"
result = 42
*/
#include <time.h>
#include <ctime>
int main() {
  std::tm in[2]{};
  struct tm *p = in;
  p[1].tm_hour = 12;
  p[0].tm_min = 30;
  return in[1].tm_hour + in[0].tm_min;
}
