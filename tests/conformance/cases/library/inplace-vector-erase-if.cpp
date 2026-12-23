/* cf-test
purpose = "Report the number removed by value and predicate erasure."
clauses = ["inplace.vector.erasure"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 8> v{40, 3, 3, 5, 2, 3};
  auto n = std::erase(v, 3);
  auto m = std::erase_if(v, [](int x) { return x % 2; });
  return n == 3 && m == 1 && v.size() == 2 ? v[0] + v[1] : 1;
}
