/* cf-test
purpose = "Return the first surviving iterator including an empty erase range."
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
  std::inplace_vector<int, 6> v{7, 40, 5, 8, 2};
  auto p = v.erase(v.begin());
  auto q = v.erase(p + 1, p + 3);
  if (v.erase(q, q) != q || v.size() != 2)
    return 1;
  return *p + *q;
}
static_assert(f() == 42);
int main() { return f(); }
