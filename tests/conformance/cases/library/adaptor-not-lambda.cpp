/* cf-test
purpose = "A stored lambda predicate is invoked and negated"
clauses = ["func.not.fn"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  auto f = std::not_fn([](int n) { return n < 3; });
  return f(4) && !f(1) ? 42 : 1;
}
