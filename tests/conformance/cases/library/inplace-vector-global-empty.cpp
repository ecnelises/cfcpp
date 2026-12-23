/* cf-test
purpose = "Represent a namespace constant without live elements and reuse popped storage."
clauses = ["inplace.vector.cons","basic.memobj"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
constexpr std::inplace_vector<int, 8> zero;
static_assert(zero.size() == 0 && zero.capacity() == 8);
constexpr auto a = []() {
  std::inplace_vector<int, 8> x;
  x.push_back(4);
  x.pop_back();
  x.push_back(42);
  return x;
}();
int main() { return a[0]; }
