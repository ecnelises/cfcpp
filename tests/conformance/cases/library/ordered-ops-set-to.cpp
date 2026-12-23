/* cf-test
purpose = "Convert a range to a unique set."
clauses = ["set.cons","range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <set>
#include <ranges>
int main() {
  int a[] = {22, 22, 20};
  auto s = std::ranges::to<std::set<int>>(a);
  return s.size() == 2 ? *s.begin() + *s.rbegin() : 1;
}
