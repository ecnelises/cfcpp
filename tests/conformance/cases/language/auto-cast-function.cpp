/* cf-test
purpose = "Decay a function and call the result of a braced conversion."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>
int f(int v) { return 40 + v; }
int main() {
  static_assert(std::is_same_v<decltype(auto(f)), int (*)(int)>);
  return auto{f}(2);
}
