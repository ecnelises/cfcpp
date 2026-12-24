/* cf-test
purpose = "Let a bit cast produce an indeterminate unsigned char from a byte-sized scalar."
clauses = ["basic.indet", "bit.cast"]
mode = "run"
result = 42
*/
#include <bit>
int main() {
  signed char x;
  auto y = std::bit_cast<unsigned char>(x);
  y = 42;
  return y;
}
