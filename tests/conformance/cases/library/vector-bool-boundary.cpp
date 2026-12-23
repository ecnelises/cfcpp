/* cf-test
purpose = "Address bits on both sides of the first packed word boundary."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
constexpr int f() {
  std::vector<bool> v(65, true);
  v[64] = false;
  v[0].flip();
  return !v[0] && v[63] && !v[64] ? 42 : 1;
}
static_assert(f() == 42);
int main() { return f(); }
