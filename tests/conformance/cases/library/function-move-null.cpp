/* cf-test
purpose = "A null function pointer produces an empty wrapper"
clauses = ["func.wrap.move.ctor","func.wrap.move.util"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int main() {
  using F = int (*)();
  F p = nullptr;
  std::move_only_function<int()> f = p;
  return !f ? 42 : 0;
}
