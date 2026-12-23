/* cf-test
purpose = "Evaluate the placement argument when the replaceable allocation call is omitted."
clauses = ["expr.const","expr.new"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
constexpr int test() {
  int i = 40;
  auto p = new ((++i, std::nothrow)) int(1);
  i += *p;
  delete p;
  return i;
}
static_assert(test() == 42);
int main() { return test(); }
