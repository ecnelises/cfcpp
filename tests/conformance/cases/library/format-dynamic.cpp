/* cf-test
purpose = "A dynamic format parses the current string at runtime and reports a mismatched specifier."
clauses = ["format.fmt.string", "format.functions", "format.error"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
int main() {
  std::string fmt = "x={:03}";
  auto s = std::format(std::dynamic_format(fmt), 42);
  if (s != "x=042")
    return 1;
  fmt = "{} {:s}";
  try {
    std::format(std::dynamic_format(fmt), 1, 2);
  } catch (const std::format_error &) {
    return 42;
  }
  return 2;
}
