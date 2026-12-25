/* cf-test
purpose = "An empty outer range contributes neither inner elements nor delimiters."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
#include <string>
int main() {
  auto v = std::views::empty<std::string> | std::views::join_with('x');
  return v.begin() == v.end() && v.empty() ? 42 : 1;
}
