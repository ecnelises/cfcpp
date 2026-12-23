/* cf-test
purpose = "Insert and assign from distinct iota views."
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
#include <ranges>
int main() {
  std::inplace_vector<int, 6> v;
  auto rg = std::views::iota(20, 23);
  v.append_range(rg);
  if (v.back() != 22)
    return 1;
  v.assign_range(std::views::iota(20, 22));
  return v[0] + v[1] + 1;
}
