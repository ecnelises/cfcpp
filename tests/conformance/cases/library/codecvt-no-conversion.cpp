/* cf-test
purpose = "Keep the output unmodified when input requires no conversion."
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
  const char x[] = "abc";
  char y[4]{};
  const char *p = nullptr;
  char *q = nullptr;
  auto r = f.in(st, x, x + 3, p, y, y + 4, q);
  return r == CV::noconv && q == y && y[0] == 0 &&
                 f.length(st, x, x + 3, 2) == 2
             ? 42
             : 1;
}
