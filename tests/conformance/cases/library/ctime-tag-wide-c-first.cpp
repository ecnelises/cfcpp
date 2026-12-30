/* cf-test
purpose = "Keep calendar type identity when the wide character C header precedes the time headers."
clauses = ["ctime.syn", "cwchar.syn"]
mode = "run"
result = 42
*/
#include <wchar.h>
#include <time.h>
#include <ctime>
namespace api {
int f(struct tm v);
}
int api::f(std::tm obj) { return int(obj.tm_yday); }
int main() {
  ::tm t{};
  t.tm_yday = 42;
  return api::f(t);
}
