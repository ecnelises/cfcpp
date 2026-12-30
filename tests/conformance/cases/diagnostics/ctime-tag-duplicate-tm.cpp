/* cf-test
purpose = "Reject two function definitions that differ only by tm spelling."
clauses = ["ctime.syn", "basic.def.odr"]
mode = "diagnose"
code = "E.sema"
*/
#include <time.h>
#include <ctime>
void f(tm *) {}
void f(std::tm *) {} // cf-fail
int main() { return 42; }
