/* cf-test
purpose = "Bind references into the constant image of a temporary range"
clauses = ["stmt.expand", "expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
constexpr std::array<int, 2> f() {
  if consteval {
    return {20, 22};
  } else {
    return {0, 0};
  }
}
int main() {
  int n = 0;
  template for (constexpr int const &x : f()) { n += x; }
  return n;
}
