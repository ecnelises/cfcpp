/* cf-test
purpose = "Retain a trailing incomplete scalar after a valid prefix."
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
  const char8_t x[] = u8"x🌱";
  char32_t y[2]{};
  const char8_t *p = nullptr;
  char32_t *q = nullptr;
  auto r = f.in(st, x, x + 4, p, y, y + 2, q);
  return r == CV::partial && p == x + 1 && q == y + 1 ? 42 : 1;
}
