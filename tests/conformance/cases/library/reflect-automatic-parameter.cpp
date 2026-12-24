/* cf-test
purpose = "Read reflected function parameters and automatic variables"
clauses = ["meta.reflection.extract", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int foo(int n) {
  int x = n + 1;
  return extract<int>(^^x) + extract<int>(^^n) + 1;
}
static_assert(foo(20) == 42);
int main() { return 42; }
