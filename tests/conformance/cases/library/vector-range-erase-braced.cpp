/* cf-test
purpose = "Infer the element type for a braced erase value."
clauses = ["vector.erasure"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_algorithm_default_value_type = 202403}
*/
#include <vector>
#include <type_traits>
struct N {
  int i;
  friend bool operator==(N, N) = default;
};
int main() {
  std::vector<N> v{{42}, {0}};
  auto n = std::erase(v, {0});
  return n == 1 ? v[0].i : 1;
}
