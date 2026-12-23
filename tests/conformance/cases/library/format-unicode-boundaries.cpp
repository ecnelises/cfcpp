/* cf-test
purpose = "Truncation preserves flag, Indic, Hangul and combining sequences."
clauses = ["format.string.std", "format.functions"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
  if (std::format("{:.1}", "\r\nX") != "\r\n")
    return 1;
  if (std::format("{:.1}", "🇨🇳🇯🇵") != "🇨🇳")
    return 2;
  if (std::format("{:.1}", "क्\u0937B") != "क्ष")
    return 3;
  if (std::format("{:.2}", "각x") != "각")
    return 4;
  if (std::format("{:.1}", "\u0600abcd") != "\u0600a")
    return 5;
  if (std::format("{:.2}", "A\u0301B\ufe0fC") != "A\u0301B\ufe0f")
    return 6;
  return 42;
}
