/* cf-test
purpose = "Each gap in the outer range gets a delimiter even around empty rows."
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
  std::string rows[]{"", "", "x", "", "z", ""};
  auto v = rows | std::views::join_with('/');
  std::string s;
  for (char c : v) s += c;
  return s == "//x//z/" ? 42 : 1;
}
