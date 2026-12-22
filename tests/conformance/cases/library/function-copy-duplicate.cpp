/* cf-test
purpose = "The copy assigned target survives clearing the original wrapper"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  std::copyable_function<int()> f = []() { return 42; };
  std::copyable_function<int()> g;
  g = f;
  f = nullptr;
  return g();
}
