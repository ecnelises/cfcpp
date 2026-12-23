/* cf-test
purpose = "Account for complete input characters in the external byte count."
clauses = ["locale.codecvt.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
#include <string>
using State = std::mbstate_t;
using CV = std::codecvt_base;
using Bytes = std::codecvt<char, char, State>;
using Wide = std::codecvt<wchar_t, char, State>;
using UTF16 = std::codecvt<char16_t, char8_t, State>;
using UTF32 = std::codecvt<char32_t, char8_t, State>;
int main() {
  const auto &f = std::use_facet<UTF32>(std::locale::classic());
  State st{};
  const char8_t x[] = u8"€🌱.";
  return f.length(st, x, x + 8, 2) == 7 && f.length(st, x, x + 5, 2) == 3 ? 42
                                                                          : 1;
}
