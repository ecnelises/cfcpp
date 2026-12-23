/* cf-test
purpose = "Insert multiple copies of a potentially shifted element."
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
  std::inplace_vector<int, 6> v{1, 2, 7};
  auto p = v.insert(v.begin() + 1, v[2]);
  if (*p != 7 || v[2] != 2)
    return 1;
  auto q = v.insert(v.cbegin(), 2, v[1]);
  return q == v.begin() && v.size() == 6 && v[5] == 7 ? v[0] * 6 : 2;
}
static_assert(f() == 42);
int main() { return f(); }
