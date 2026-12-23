/* cf-test
purpose = "A vector of integers uses sequence syntax."
clauses = ["format.range.fmtdef", "format.range.formatter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 42};
  return std::format("{}", v) == "[1, 2, 42]" ? 42 : 1;
}
