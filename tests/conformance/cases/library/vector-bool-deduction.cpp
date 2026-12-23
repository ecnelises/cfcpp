/* cf-test
purpose = "Deduce the bool specialization from a pair of array iterators."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  bool a[] = {true, false, true};
  std::vector v(a, a + 3);
  static_assert(std::is_same_v<decltype(v), std::vector<bool>>);
  return v[0] && !v[1] && v[2] ? 42 : 1;
}
