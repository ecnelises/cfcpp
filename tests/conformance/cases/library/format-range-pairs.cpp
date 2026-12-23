/* cf-test
purpose = "A sequence of pairs can request map punctuation with or without outer braces."
clauses = ["format.range.formatter", "format.tuple"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <array>
#include <format>
int main() {
  std::array<std::pair<int, int>, 2> v{{{3, 4}, {1, 5}}};
  auto s = std::format("{:m} {:nm}", v, v);
  return s == "{3: 4, 1: 5} 3: 4, 1: 5" ? 42 : 1;
}
