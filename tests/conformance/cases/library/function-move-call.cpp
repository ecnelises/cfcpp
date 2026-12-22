/* cf-test
purpose = "The wrapper invokes a stored function pointer"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int f(int x) { return x + 1; }
int main() {
  std::move_only_function<int(int)> g = f;
  return g(41);
}
