/* cf-test
purpose = "Borrow a closure that mutates captured external state"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int main() {
  int n = 40;
  auto g = [&n](int v) { return n += v; };
  std::function_ref<int(int)> f = g;
  return f(2);
}
