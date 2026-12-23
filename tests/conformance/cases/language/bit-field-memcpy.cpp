/* cf-test
purpose = "A representation copy carries the initialized bits without reading an adjacent uninitialized field."
clauses = ["class.bit","basic.types"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
struct Bits {
  unsigned x : 3, y : 6;
};
int main() {
  Bits a, b;
  a.y = 42;
  std::memcpy(&b, &a, sizeof(Bits));
  return b.y;
}
