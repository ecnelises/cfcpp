/* cf-test
purpose = "Construct a wrapper from a closure and forward an integer"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int main() {
  std::move_only_function<int(int)> f = [](int n) { return n + 1; };
  return f(41);
}
