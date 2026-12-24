/* cf-test
purpose = "Initialize and assign objects of type std::byte."
clauses = ["basic.indet", "cstddef.syn"]
mode = "run"
result = 42
*/
#include <cstddef>
int main() {
  std::byte x;
  std::byte y = x;
  std::byte z;
  z = y;
  z = std::byte{42};
  return std::to_integer<int>(z);
}
