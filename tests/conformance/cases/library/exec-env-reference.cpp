/* cf-test
purpose = "Unwrap reference wrappers on environment construction"
clauses = ["exec.env", "exec.prop"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <functional>

namespace ex = std::execution;
struct Q {};
int main() {
  int x = 0;
  ex::prop p{Q{}, std::ref(x)};
  ex::env e{std::ref(p)};
  e.query(Q{}) = 42;
  return x;
}
