/* cf-test
purpose = "Move assignment transfers the callable and assignment from nullptr clears a wrapper"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  std::copyable_function<int()> f = []() { return 42; }, g;
  g = std::move(f);
  f = nullptr;
  return !f ? g() : 0;
}
