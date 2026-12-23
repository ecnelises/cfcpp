/* cf-test
purpose = "Expose optional references without inserting when full."
clauses = ["inplace.vector.modifiers"]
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
  std::inplace_vector<int, 2> v;
  auto x = v.try_push_back(40);
  auto y = v.try_emplace_back(2);
  auto z = v.try_push_back(7);
  return !z && &*x == v.data() ? *x + *y : 1;
}
static_assert(f() == 42);
int main() { return f(); }
