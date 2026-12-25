/* cf-test
purpose = "Flatten strings with a multi-character separator kept by the closure."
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
  std::string rows[]{"the", "quick", "fox"};
  auto separate = std::views::join_with(std::string(" | "));
  std::string result;
  for (char c : rows | separate) result += c;
  return result == "the | quick | fox" ? 42 : 1;
}
