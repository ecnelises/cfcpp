/* cf-test
purpose = "The binary operations retain byte type and the compound operations return the original lvalue."
clauses = ["support.types.byteops"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
int main() {
  std::byte x{48}, y{7};
  std::byte mask{15};
  auto &ref = (x ^= y);
  auto z = ((ref & mask) << 2) | std::byte{14};
  return (&ref == &x && std::to_integer<int>(z >> 1) == 15 &&
          noexcept(x |= mask))
             ? 42
             : 0;
}
