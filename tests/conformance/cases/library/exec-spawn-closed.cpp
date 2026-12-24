/* cf-test
purpose = "Skip startup if a scope is already closed"
clauses = ["exec.spawn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
int main() {
  int x = 0;
  simple_counting_scope s;
  s.close();
  spawn(just(42) | then([&](int n) noexcept { x = n; }), s.get_token());
  return x ? 1 : 42;
}
