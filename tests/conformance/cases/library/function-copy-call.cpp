/* cf-test
purpose = "The wrapper invokes a stored function pointer"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int f(int x) { return x + 1; }
int main() {
  std::copyable_function<int(int)> g = f;
  return g(41);
}
