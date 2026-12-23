/* cf-test
purpose = "Decode one-, three- and four-byte UTF-8 sequences to UTF-32."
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
  const char8_t x[] = u8"A€🌱";
  char32_t y[3]{};
  const char8_t *p = nullptr;
  char32_t *q = nullptr;
  auto r = f.in(st, x, x + 8, p, y, y + 3, q);
  return r == CV::ok && p == x + 8 && q == y + 3 && y[1] == 0x20ac &&
                 y[2] == 0x1f331
             ? 42
             : 1;
}
