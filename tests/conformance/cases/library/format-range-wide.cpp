/* cf-test
purpose = "Format a range of wide two-element tuples as a map."
clauses = ["format.range.formatter", "format.tuple"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <array>
#include <format>
#include <tuple>
int main() {
  std::array<std::tuple<int, std::wstring>, 2> v{{{42, L"hi"}, {21, L"yes"}}};
  return std::format(L"{:m}", v) == L"{42: \"hi\", 21: \"yes\"}" ? 42 : 1;
}
