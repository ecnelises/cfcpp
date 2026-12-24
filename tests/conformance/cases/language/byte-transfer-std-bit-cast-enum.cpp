/* cf-test
purpose = "Let a bit cast preserve a byte without integral promotion."
clauses = ["basic.indet", "bit.cast", "cstddef.syn"]
mode = "run"
result = 42
*/
#include <bit>
#include <cstddef>
int main() {
  unsigned char x;
  auto b = std::bit_cast<std::byte>(x);
  auto y = std::bit_cast<unsigned char>(b);
  y = 42;
  return y;
}
