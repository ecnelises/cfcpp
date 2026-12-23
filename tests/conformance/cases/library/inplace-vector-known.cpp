/* cf-test
purpose = "Construct from static spans and fixed arrays at the exact capacity."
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
#include <array>
#include <span>
int main() {
  std::array<int, 2> a{40, 2};
  std::span<int, 2> s(a);
  std::inplace_vector<int, 2> v(std::from_range, s);
  std::inplace_vector<int, 2> w(std::from_range, a);
  return v == w ? v.front() + w.back() : 1;
}
