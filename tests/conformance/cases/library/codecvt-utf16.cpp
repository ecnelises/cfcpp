/* cf-test
purpose = "Expand a supplementary UTF-8 scalar into a UTF-16 surrogate pair."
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
  const auto &f = std::use_facet<UTF16>(std::locale::classic());
  State st{};
  const char8_t x[] = u8"A🌱";
  char16_t y[3]{};
  const char8_t *p = nullptr;
  char16_t *q = nullptr;
  auto r = f.in(st, x, x + 5, p, y, y + 3, q);
  return r == CV::ok && p == x + 5 && q == y + 3 && y[1] == 0xd83c &&
                 y[2] == 0xdf31
             ? 42
             : 1;
}
