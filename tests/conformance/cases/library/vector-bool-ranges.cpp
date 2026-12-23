/* cf-test
purpose = "Convert a range of integers in all range modifiers."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
#include <ranges>
int main() {
  int a[] = {1, 0, 7};
  std::vector<bool> v(std::from_range, a);
  v.append_range(a);
  auto p = v.insert_range(v.begin() + 1, a);
  if (v.size() != 9 || !p[0] || p[1])
    return 1;
  v.assign_range(a);
  return v.size() == 3 && v.front() && !v[1] && v.back() ? 42 : 2;
}
