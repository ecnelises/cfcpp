/* cf-test
purpose = "A const-qualified wrapper accepts invocation on a const object"
clauses = ["func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int main() {
  const std::move_only_function<int(int) const> f = [](int n) { return n; };
  return f(42);
}
