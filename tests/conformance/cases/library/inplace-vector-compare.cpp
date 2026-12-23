/* cf-test
purpose = "Compare length after a common prefix and compare equal sequences."
clauses = ["inplace.vector.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
constexpr int f() {
  std::inplace_vector<int, 3> a{1}, b{1, 2}, c{1, 2};
  return a < b && b > a && b == c && a != c && (c <=> a) > 0 ? 42 : 1;
}
static_assert(f() == 42);
int main() { return f(); }
