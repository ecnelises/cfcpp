/* cf-test
purpose = "Choose a character sequence, string presentation or debug string presentation."
clauses = ["format.range.formatter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <array>
#include <format>
int main() {
  std::array<char, 2> v{'a', 'b'};
  return std::format("{} {:s} {:?s}", v, v, v) == "['a', 'b'] ab \"ab\"" ? 42
                                                                         : 1;
}
