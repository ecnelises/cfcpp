/* cf-test
purpose = "Copying preserves the alias while assignment copies only the value."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v{1, 0, 1};
  auto a = v[1];
  auto b = a;
  b = v[0];
  v[0] = false;
  a.flip();
  return !b && !v[1] && !v[0] && v[2] ? 42 : 1;
}
