/* cf-test
purpose = "Debug output escapes each isolated surrogate or overlong UTF-8 code unit."
clauses = ["format.string.std", "format.functions", "format.string.escaped"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
int main() {
  wchar_t bad[] = {wchar_t(0xd800), L'x', wchar_t(0xdc00), 0};
  if (std::format(L"{:?}", bad) != L"\"\\x{d800}x\\x{dc00}\"")
    return 1;
  if (std::format("{:?}", "\xf0\x80\x80\x80") !=
      "\"\\x{f0}\\x{80}\\x{80}\\x{80}\"")
    return 2;
  return 42;
}
