/* cf-test
purpose = "Require no final shift bytes for the identity conversion."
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
  const auto &f = std::use_facet<Bytes>(std::locale::classic());
  State st{};
  char y[2]{};
  char *q = nullptr;
  auto r = f.unshift(st, y, y + 2, q);
  return r == CV::noconv && q == y ? 42 : 1;
}
