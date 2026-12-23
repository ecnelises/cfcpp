/* cf-test
purpose = "Reject a deleted allocation function."
clauses = ["expr.new","dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <new>
#include <cstdlib>
struct S {
  void *operator new(std::size_t) = delete;
};
void f() { new S; } // cf-fail
