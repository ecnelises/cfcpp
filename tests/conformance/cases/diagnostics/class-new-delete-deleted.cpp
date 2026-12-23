/* cf-test
purpose = "Reject the selected deleted deallocation function."
clauses = ["expr.delete","dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <new>
#include <cstdlib>
struct S {
  void operator delete(void *) = delete;
};
void f(S *p) { delete p; } // cf-fail
