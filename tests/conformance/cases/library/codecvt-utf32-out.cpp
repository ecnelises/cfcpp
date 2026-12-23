/* cf-test
purpose = "Encode a three-byte character and the maximum scalar."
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
  const char32_t x[] = {0x20ac, 0x10ffff};
  char8_t y[8]{};
  const char32_t *p = nullptr;
  char8_t *q = nullptr;
  auto r = f.out(st, x, x + 2, p, y, y + 7, q);
  return r == CV::ok && p == x + 2 && q == y + 7 && y[0] == 0xe2 &&
                 y[3] == 0xf4 && y[6] == 0xbf
             ? 42
             : 1;
}
