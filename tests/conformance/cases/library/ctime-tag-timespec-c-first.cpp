/* cf-test
purpose = "Match an elaborated timespec parameter with std::timespec after time.h."
clauses = ["ctime.syn", "dcl.type.elab"]
mode = "run"
result = 42
*/
#include <time.h>
#include <ctime>
namespace api {
int f(struct timespec v);
}
int api::f(std::timespec obj) { return int(obj.tv_nsec); }
int main() {
  ::timespec t{};
  t.tv_nsec = 42;
  return api::f(t);
}
