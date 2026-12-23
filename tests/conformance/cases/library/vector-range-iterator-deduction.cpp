/* cf-test
purpose = "Deduce a vector from a pair of random access iterators."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  int a[] = {40, 2};
  std::vector v(a, a + 2);
  static_assert(std::is_same_v<decltype(v), std::vector<int>>);
  return v[0] + v[1];
}
