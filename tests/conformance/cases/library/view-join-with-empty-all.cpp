/* cf-test
purpose = "An empty pattern over only empty inner ranges gives an empty result."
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
  std::string rows[4];
  auto v = std::views::join_with(rows, std::views::empty<char>);
  return v.begin() == v.end() ? 42 : 1;
}
