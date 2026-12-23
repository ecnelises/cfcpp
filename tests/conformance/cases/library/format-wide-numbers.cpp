/* cf-test
purpose = "A wide format combines numeric prefixes, text and nearest-even rounding."
clauses = ["format.functions", "format.formatter.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
  auto s = std::format(L"x={:#06x} {} {:.1f}", 42, L"ok", 3.25);
  return s == L"x=0x002a ok 3.2" ? 42 : 1;
}
