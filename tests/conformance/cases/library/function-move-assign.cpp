/* cf-test
purpose = "Move assignment transfers the callable and assignment from nullptr clears a wrapper"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int main() {
  std::move_only_function<int()> f = []() { return 42; }, g;
  g = std::move(f);
  f = nullptr;
  return !f ? g() : 0;
}
