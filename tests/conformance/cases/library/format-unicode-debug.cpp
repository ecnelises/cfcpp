/* cf-test
purpose = "Debug presentation escapes invalid units and isolated combining marks."
clauses = ["format.string.std", "format.functions", "format.string.escaped"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
int main() {
  if (std::format("{:?}", "\xc3\x28\x80") != "\"\\x{c3}(\\x{80}\"")
    return 1;
  if (std::format("{:?}", "\u0301A\u0301\u00a0") !=
      "\"\\u{301}A\u0301\\u{a0}\"")
    return 2;
  if (std::format(L"{:?}", L"\u200d\ue000") != L"\"\\u{200d}\\u{e000}\"")
    return 3;
  if (std::format("{:?}", '\xfe') != "'\\x{fe}'")
    return 4;
  return 42;
}
