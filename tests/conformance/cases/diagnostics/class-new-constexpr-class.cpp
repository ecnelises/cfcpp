/* cf-test
purpose = "Reject a call to class-specific allocation in a constant expression."
clauses = ["expr.const","expr.new"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <new>
#include <cstdlib>
struct S {
  void *operator new(std::size_t n) { return ::operator new(n); }
};
constexpr int f() {
  auto p = new S; // cf-fail
  delete p;
  return 42;
}
static_assert(f() == 42);
