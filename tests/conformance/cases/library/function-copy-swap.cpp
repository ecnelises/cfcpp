/* cf-test
purpose = "ADL swap exchanges an occupied and a vacant wrapper"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.util"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  std::copyable_function<int()> f, g;
  g = []() { return 42; };
  swap(f, g);
  return g == nullptr ? f() : 0;
}
