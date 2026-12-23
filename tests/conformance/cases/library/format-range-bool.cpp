/* cf-test
purpose = "A packed boolean range supports ordinary and numeric presentations."
clauses = ["format.range.formatter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <vector>
int main() {
  std::vector<bool> v{true, false, true};
  return std::format("{} {:n:d}", v, v) == "[true, false, true] 1, 0, 1" ? 42
                                                                         : 1;
}
