/* cf-test
purpose = "Reject an overlong UTF-8 encoding after a valid prefix."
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
  const char8_t x[] = {65, 0xc0, 0x80};
  char32_t y[2]{};
  const char8_t *p = nullptr;
  char32_t *q = nullptr;
  auto r = f.in(st, x, x + 3, p, y, y + 2, q);
  return r == CV::error && p == x + 1 && q == y + 1 && y[0] == 65 ? 42 : 1;
}
