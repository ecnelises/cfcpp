/* cf-test
purpose = "Make zero capacity empty and trivial even for a non-default-constructible type."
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
struct X {
  X() = delete;
  X(int) {}
  ~X() {}
};
using V = std::inplace_vector<X, 0>;
static_assert(std::is_empty_v<V>);
static_assert(std::is_trivially_copyable_v<V>);
static_assert(std::is_trivially_default_constructible_v<V>);
int main() {
  V v;
  return v.begin() == v.end() && !v.try_emplace_back(7) ? 42 : 0;
}
