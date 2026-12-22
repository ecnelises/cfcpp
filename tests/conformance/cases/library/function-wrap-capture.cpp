/* cf-test
purpose = "A stateful lambda keeps the captured value for later calls"
clauses = ["func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  int n = 40;
  std::function<int(int)> f = [n](int i) { return i + n; };
  return f(2);
}
