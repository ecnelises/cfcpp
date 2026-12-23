/* cf-test
purpose = "Decode a pair of basic execution characters into wide characters."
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
  const auto &f = std::use_facet<Wide>(std::locale::classic());
  State st{};
  const char x[] = "a!";
  wchar_t y[2]{};
  const char *p = nullptr;
  wchar_t *q = nullptr;
  auto r = f.in(st, x, x + 2, p, y, y + 2, q);
  return r == CV::ok && p == x + 2 && q == y + 2 && y[1] == L'!' ? 42 : 1;
}
