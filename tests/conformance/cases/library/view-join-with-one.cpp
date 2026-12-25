/* cf-test
purpose = "A single empty row has no separator even with a nonempty pattern."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
#include <string>
int main() {
  std::string rows[1];
  auto v = rows | std::views::join_with('!');
  return v.begin() == v.end() ? 42 : 1;
}
