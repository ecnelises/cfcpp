/* cf-test
purpose = "Use each value of a constant array as an array bound"
clauses = ["stmt.expand", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
consteval int f() {
  constexpr std::array<int, 3> arr{1, 2, 3};
  int sum = 0;
  template for (constexpr int n : arr) { sum += sizeof(char[n]); }
  return sum;
}
static_assert(f() == 6);
int main() { return f() * 7; }
