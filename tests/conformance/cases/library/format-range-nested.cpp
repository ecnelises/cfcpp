/* cf-test
purpose = "Nested sequence formatters share the argument index for a dynamic element width."
clauses = ["format.range.formatter", "format.context"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <vector>
int main() {
  std::vector<std::vector<int>> v{{1, 2}, {3, 42}};
  auto s = std::format("{:::0{}X}", v, 3);
  return s == "[[001, 002], [003, 02A]]" ? 42 : 1;
}
