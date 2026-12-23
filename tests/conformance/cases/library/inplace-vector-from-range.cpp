/* cf-test
purpose = "Construct from a built-in array and append a second copy in constant evaluation."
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
  int a[] = {1, 2};
  std::inplace_vector<int, 5> v(std::from_range, a);
  v.append_range(a);
  v[2] = 40;
  return v[2] + v[3];
}
static_assert(test() == 42);
int main() { return test(); }
