/* cf-test
purpose = "Constructing a move-only wrapper from an empty copyable one propagates emptiness"
clauses = ["func.wrap.copy.ctor","func.wrap.move.ctor"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  std::copyable_function<int()> x;
  std::move_only_function<long()> y = std::move(x);
  return !y ? 42 : 0;
}
