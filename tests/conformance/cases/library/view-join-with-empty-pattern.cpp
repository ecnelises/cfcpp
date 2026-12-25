/* cf-test
purpose = "An empty delimiter and empty inner ranges do not stall the iterator."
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
  std::string rows[]{"", "ab", "", "c", ""};
  auto joined = std::views::join_with(rows, std::views::empty<char>);
  std::string result;
  for (char c : joined) result += c;
  return result == "abc" ? 42 : 1;
}
