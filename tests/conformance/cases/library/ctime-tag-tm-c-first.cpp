/* cf-test
purpose = "Match an elaborated tm parameter with std::tm when time.h is included first."
clauses = ["ctime.syn", "dcl.type.elab"]
mode = "run"
result = 42
*/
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
