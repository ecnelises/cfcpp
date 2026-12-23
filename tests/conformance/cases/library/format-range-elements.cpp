/* cf-test
purpose = "An explicit element format combines with bracket suppression."
clauses = ["format.range.formatter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <array>
#include <format>
int main() {
  std::array<int, 3> v{1, 2, 42};
  return std::format("{:n:02x}", v) == "01, 02, 2a" ? 42 : 1;
}
