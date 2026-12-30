/* cf-test
purpose = "Reject a pointer to an unrelated namespace-local calendar tag."
clauses = ["ctime.syn", "over.match"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <time.h>
namespace mine {
struct tm;
}
void take(::tm *);
int main() {
  mine::tm *p = nullptr;
  take(p); // cf-fail
  return 42;
}
