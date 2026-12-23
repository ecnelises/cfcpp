/* cf-test
purpose = "Format a stream range in one pass with alternate hexadecimal output."
clauses = ["format.range.formatter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <ranges>
#include <sstream>
int main() {
  std::istringstream input("15 31 42");
  auto values = std::views::istream<int>(input);
  return std::format("{::#x}", values) == "[0xf, 0x1f, 0x2a]" ? 42 : 1;
}
