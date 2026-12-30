/* cf-test
purpose = "Reject a second definition of the C calendar tag."
clauses = ["ctime.syn", "basic.def.odr"]
mode = "diagnose"
code = "E.sema"
*/
#include <ctime>
#include <time.h>
struct tm { // cf-fail
  int f;
};
int main() { return 0; }
