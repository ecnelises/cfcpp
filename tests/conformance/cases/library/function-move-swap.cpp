/* cf-test
purpose = "ADL swap exchanges an occupied and a vacant wrapper"
clauses = ["func.wrap.move.ctor","func.wrap.move.util"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int main() {
  std::move_only_function<int()> f, g;
  g = []() { return 42; };
  swap(f, g);
  return g == nullptr ? f() : 0;
}
