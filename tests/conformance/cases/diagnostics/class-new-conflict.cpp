/* cf-test
purpose = "Reject usual sized delete matching a placement function."
clauses = ["expr.new"]
mode = "diagnose"
code = "E.new.deallocation"
*/
#include <new>
#include <cstdlib>
struct S {
  void *operator new(std::size_t, std::size_t);
  void operator delete(void *, std::size_t);
};
void f() { new (2) S; } // cf-fail
