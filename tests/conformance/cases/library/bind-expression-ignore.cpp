/* cf-test
purpose = "A binder can ignore additional arguments when the target is nullary"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
constexpr int result() { return 42; }
int main() {
  auto f = std::bind(result);
  return f(2, 3);
}
