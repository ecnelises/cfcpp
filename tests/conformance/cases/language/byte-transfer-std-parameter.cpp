/* cf-test
purpose = "Forward a std::byte by value without evaluating its bits."
clauses = ["basic.indet", "cstddef.syn", "expr.call"]
mode = "run"
result = 42
*/
#include <cstddef>
std::byte f(std::byte b) { return b; }
int main() {
  std::byte x;
  auto y = f(x);
  y = std::byte{42};
  return std::to_integer<int>(y);
}
