/* cf-test
purpose = "A pair accepts default brackets, map punctuation and bare elements."
clauses = ["format.tuple"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <tuple>
int main() {
  std::pair<int, int> p{3, 4};
  auto a = std::format("{} {:m} {:n}", p, p, p);
  return a == "(3, 4) 3: 4 3, 4" ? 42 : 1;
}
