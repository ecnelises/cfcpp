/* cf-test
purpose = "Verify the degenerate conversion properties of the byte facet."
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
  const auto &f = std::use_facet<Bytes>(std::locale::classic());
  State st{};
  return f.always_noconv() && f.encoding() == 1 && f.max_length() == 1 ? 42 : 1;
}
