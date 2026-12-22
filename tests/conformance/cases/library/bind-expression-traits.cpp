/* cf-test
purpose = "The placeholder and bind-expression traits recognize standard wrapper types"
clauses = ["func.bind.isbind","func.bind.isplace","func.bind.place"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
static_assert(std::is_placeholder_v<decltype(_1)> == 1);
static_assert(std::is_placeholder_v<decltype(_2)> == 2);
int f(int x) { return x; }
int main() {
  auto g = std::bind(f, _1);
  static_assert(std::is_bind_expression_v<decltype(g)>);
  return g(42);
}
