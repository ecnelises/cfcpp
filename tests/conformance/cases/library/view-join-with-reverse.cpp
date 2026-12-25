/* cf-test
purpose = "Decrement from the end crosses empty ranges and both pattern elements."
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
  std::string rows[]{"", "x", "", "yz", ""};
  std::string p = "ab", result;
  auto v = std::views::join_with(rows, p);
  auto i = v.end();
  while (i != v.begin()) result += *--i;
  return result == "bazybabaxba" ? 42 : 1;
}
