/* cf-test
purpose = "Transfer uninitialized std::byte bit fields."
clauses = ["basic.indet", "cstddef.syn", "class.bit"]
mode = "run"
result = 42
*/
#include <cstddef>
struct S {
  std::byte b : 5;
};
int main() {
  S s;
  std::byte x = s.b;
  s.b = x;
  s.b = std::byte{10};
  return std::to_integer<int>(s.b) + 32;
}
