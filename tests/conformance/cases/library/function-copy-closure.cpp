/* cf-test
purpose = "Construct a wrapper from a closure and forward an integer"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  std::copyable_function<int(int)> f = [](int n) { return n + 1; };
  return f(41);
}
