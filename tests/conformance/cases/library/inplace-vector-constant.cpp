/* cf-test
purpose = "Mix checked and unchecked emplacement at compile time."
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
  v.push_back(40);
  v.unchecked_emplace_back(2);
  return v[0] + v[1];
}
static_assert(f() == 42);
int main() { return f(); }
