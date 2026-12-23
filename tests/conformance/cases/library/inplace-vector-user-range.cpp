/* cf-test
purpose = "Accept a user range with a value-independent size."
clauses = ["inplace.vector.cons","expr.const"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
struct R {
  int x[2];
  int *begin() { return x; }
  int *end() { return x + 2; }
  constexpr int size() const { return 2; }
};
int main() {
  R r{{40, 2}};
  std::inplace_vector<int, 2> v(std::from_range, r);
  return v[0] + v[1];
}
