/* cf-test
purpose = "Preserve iterators when inserting or appending an empty range."
clauses = ["vector.modifiers"]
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
  std::vector<int> v{42};
  auto p = v.insert_range(v.begin(), std::views::empty<int>);
  v.append_range(std::views::empty<int>);
  if (p != v.begin() || v.size() != 1)
    return 1;
  auto x = *p;
  v.assign_range(std::views::empty<int>);
  return v.empty() ? x : 2;
}
