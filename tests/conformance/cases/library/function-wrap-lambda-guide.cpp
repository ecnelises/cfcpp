/* cf-test
purpose = "Callable object deduction obtains the signature of a lambda call operator"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  std::function f = [](int n) { return n + 1; };
  return f(41);
}
