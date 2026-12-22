/* cf-test
purpose = "A null function pointer produces an empty wrapper"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.util"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  using F = int (*)();
  F p = nullptr;
  std::copyable_function<int()> f = p;
  return !f ? 42 : 0;
}
