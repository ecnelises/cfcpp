/* cf-test
purpose = "Diagnose excess elements during initializer list assignment with bad_alloc."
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
  std::inplace_vector<int, 2> x{1, 2};
  try {
    x.assign({1, 2, 3});
  } catch (const std::bad_alloc &) {
    return 42;
  }
  return 1;
}
