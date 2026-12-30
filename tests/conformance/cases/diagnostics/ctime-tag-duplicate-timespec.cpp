/* cf-test
purpose = "Reject two function definitions that differ only by timespec spelling."
clauses = ["ctime.syn", "basic.def.odr"]
mode = "diagnose"
code = "E.sema"
*/
#include <ctime>
#include <time.h>
void f(timespec &) {}
void f(std::timespec &) {} // cf-fail
int main() { return 42; }
