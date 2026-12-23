/* cf-test
purpose = "Prefer the fill constructor to the iterator guide for integers."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector v(2, 21);
  static_assert(std::is_same_v<decltype(v), std::vector<int>>);
  return v[0] + v[1];
}
