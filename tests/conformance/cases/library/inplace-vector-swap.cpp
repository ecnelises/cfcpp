/* cf-test
purpose = "Exchange sequences with unequal lengths in constant evaluation."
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
  std::inplace_vector<int, 6> a{2, 17, 1}, b{40};
  swap(a, b);
  if (a.front() != 40 || a.size() != 1 || b.size() != 3 || b.back() != 1)
    return 1;
  a.swap(b);
  return a[0] + b[0];
}
static_assert(f() == 42);
int main() { return f(); }
