/* cf-test
purpose = "A const-qualified wrapper accepts invocation on a const object"
clauses = ["func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  const std::copyable_function<int(int) const> f = [](int n) { return n; };
  return f(42);
}
