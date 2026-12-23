/* cf-test
purpose = "Deduce the value type from a direct list initializer."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector v{40, 2};
  static_assert(std::is_same_v<decltype(v), std::vector<int>>);
  return v[0] + v[1];
}
