/* cf-test
purpose = "Disallow allocating placement functions at compile time."
clauses = ["expr.const","expr.new"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <new>
#include <cstdlib>
void *operator new(std::size_t, int);
constexpr int f() {
  auto p = new (4) int(42); // cf-fail
  delete p;
  return 42;
}
static_assert(f() == 42);
