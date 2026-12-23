/* cf-test
purpose = "A set uses braces and an explicit empty element specifier disables automatic quoting."
clauses = ["format.range.fmtset"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <set>
int main() {
  std::set<std::string> v{"a", "c", "b"};
  auto s = std::format("{} {:n:}", v, v);
  return s == "{\"a\", \"b\", \"c\"} a, b, c" ? 42 : 1;
}
