/* cf-test
purpose = "Omit a replaceable nothrow allocation during constant evaluation."
clauses = ["expr.const","expr.new"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
constexpr int f() {
  auto p = new (std::nothrow) int(42);
  if (!p)
    return 1;
  auto v = *p;
  delete p;
  return v;
}
static_assert(f() == 42);
int main() { return f(); }
