/* cf-test
purpose = "Preserve a partially filled vector during constant copy and move."
clauses = ["inplace.vector.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
constexpr int test() {
  std::inplace_vector<int, 4> a{1, 42};
  auto b = a;
  auto c = std::move(b);
  a[1] = 0;
  a = c;
  return a[1];
}
static_assert(test() == 42);
int main() { return test(); }
