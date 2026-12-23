/* cf-test
purpose = "Reject a high surrogate followed by a nonsurrogate."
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
  const char16_t x[] = {0xd83d, 'A'};
  char8_t y[6]{};
  const char16_t *p = nullptr;
  char8_t *q = nullptr;
  return f.out(st, x, x + 2, p, y, y + 6, q) == CV::error && p == x && q == y
             ? 42
             : 1;
}
