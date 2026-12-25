/* cf-test
purpose = "Compose a join closure with a transformation of the flattened elements."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[][1]{{10}, {11}};
  auto fn = std::views::join | std::views::transform([](int i) { return i * 2; });
  auto v = a | fn;
  return v.front() + v.back();
}
