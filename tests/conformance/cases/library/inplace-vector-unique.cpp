/* cf-test
purpose = "Move unique ownership through vector construction and assignment."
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
#include <memory>
int main() {
  using V = std::inplace_vector<std::unique_ptr<int>, 2>;
  V v;
  v.push_back(std::make_unique<int>(42));
  V w(std::move(v));
  V x;
  x = std::move(w);
  return **x.begin();
}
