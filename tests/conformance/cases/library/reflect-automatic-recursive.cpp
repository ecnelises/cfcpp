/* cf-test
purpose = "Bind each reflected local to the active recursive invocation"
clauses = ["meta.reflection.extract", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int foo(int n) {
  if (n == 0)
    return 0;
  int x = n;
  auto m = constant_of(^^x);
  x++;
  int sum = foo(n - 1);
  return sum + extract<int>(m) + extract<int>(^^x);
}
static_assert(foo(5) == 35);
int main() { return 42; }
