/* cf-test
purpose = "Omit replaceable allocation calls during constant evaluation."
clauses = ["expr.const","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
constexpr int f() {
  auto p = new int(42);
  auto n = *p;
  delete p;
  return n;
}
static_assert(f() == 42);
int main() { return f(); }
