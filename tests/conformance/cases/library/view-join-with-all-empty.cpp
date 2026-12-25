/* cf-test
purpose = "Three empty ranges still leave two gaps for a nonempty pattern."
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
  std::string rows[3];
  std::string p = "ab", s;
  for (char c : std::views::join_with(rows, p)) s += c;
  return s == "abab" ? 42 : 1;
}
