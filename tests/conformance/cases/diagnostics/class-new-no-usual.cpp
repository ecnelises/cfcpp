/* cf-test
purpose = "Discard placement functions during usual delete lookup."
clauses = ["expr.delete"]
mode = "diagnose"
code = "E.delete.overload"
*/
#include <new>
#include <cstdlib>
struct S {
  void operator delete(void *, int);
};
void f(S *p) { delete p; } // cf-fail
