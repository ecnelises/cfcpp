/* cf-test
purpose = "Single byte conversions distinguish the C repertoire from UTF-8 prefixes."
clauses = ["cwchar.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <cwchar>
int main() {
  if (std::btowc('A') != L'A' || std::wctob(L'A') != 'A' ||
      std::btowc(EOF) != WEOF || std::wctob(WEOF) != EOF)
    return 1;
  if (std::btowc(0xc2) != WEOF || std::wctob(0xa2) != EOF)
    return 2;
  std::mbstate_t st{};
  char buf[4];
  if (std::wcrtomb(buf, L'\u00a2', &st) != std::size_t(-1) || errno != EILSEQ)
    return 3;
  return std::wcrtomb(nullptr, L'\u00a2', nullptr) == 1 ? 42 : 4;
}
