/* cf-test
purpose = "Encode a surrogate pair without including the source terminator."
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
  const char16_t x[] = u"A🌱";
  char8_t y[6]{};
  const char16_t *p = nullptr;
  char8_t *q = nullptr;
  auto r = f.out(st, x, x + 3, p, y, y + 5, q);
  return r == CV::ok && p == x + 3 && q == y + 5 && std::u8string(y) == u8"A🌱"
             ? 42
             : 1;
}
