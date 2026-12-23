/* cf-test
purpose = "Keep trivial moved-from elements in separate storage."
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
int main() {
  std::inplace_vector<int, 2> a{40, 2};
  auto b = std::move(a);
  return a.size() == 2 && a.data() != b.data() ? a[0] + b[1] : 0;
}
