/* cf-test
purpose = "Reject a decoded scalar above the Unicode maximum."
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
  const char8_t x[] = {0xf4, 0x90, 0x80, 0x80};
  char32_t out[4]{};
  char32_t *last = nullptr;
  const char8_t *p = nullptr;
  auto r = f.in(st, x, x + sizeof(x), p, out, out + 4, last);
  return r == CV::error && p == x + 0 && last == out + 0 ? 42 : 1;
}
