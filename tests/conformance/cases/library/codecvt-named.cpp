/* cf-test
purpose = "Look up the base identity facet after installing codecvt_byname."
clauses = ["locale.codecvt.byname"]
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
  using Named = std::codecvt_byname<char, char, State>;
  auto l = std::locale(std::locale::classic(), new Named("C"));
  return std::use_facet<Bytes>(l).always_noconv() ? 42 : 0;
}
