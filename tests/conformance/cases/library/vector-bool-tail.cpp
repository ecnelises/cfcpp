/* cf-test
purpose = "Clear unused high bits after flip, shrink and subsequent growth."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v(63);
  v.flip();
  v.resize(65);
  if (v[64] || v[63] || !v[62])
    return 1;
  v.resize(64, true);
  v.resize(128, true);
  v.resize(63);
  v.resize(129);
  return v[62] && !v[63] && !v[127] && !v[128] ? 42 : 1;
}
