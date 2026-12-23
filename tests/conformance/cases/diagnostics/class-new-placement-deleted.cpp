/* cf-test
purpose = "Require non-deleted matching placement delete."
clauses = ["expr.new"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <new>
#include <cstdlib>
struct S {
  void *operator new(std::size_t, int);
  void operator delete(void *, int) = delete;
};
void f() { new (2) S; } // cf-fail
