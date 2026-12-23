/* cf-test
purpose = "Do not emit part of the next multibyte sequence."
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
  const char32_t x[] = {65, 0x1f600};
  char8_t y[4]{};
  const char32_t *p = nullptr;
  char8_t *q = nullptr;
  auto r = f.out(st, x, x + 2, p, y, y + 4, q);
  return r == CV::partial && p == x + 1 && q == y + 1 ? 42 : 1;
}
