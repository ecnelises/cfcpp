/* cf-test
purpose = "Leave the source pointer at the invalid sequence and distinguish a partial input."
clauses = ["cwchar.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <clocale>
#include <cwchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  std::mbstate_t s{}, t{}, u{};
  const char text[] = "AB\xed\xa0\x80!";
  const char *p = text;
  wchar_t w[8]{};
  if (std::mbsrtowcs(w, &p, 8, &s) != std::size_t(-1) || p != text + 2 ||
      w[1] != L'B' || errno != EILSEQ)
    return 1;
  const wchar_t arr[] = {L'a', wchar_t(0xd801), 0};
  const wchar_t *q = arr;
  char buf[8]{};
  if (std::wcsrtombs(buf, &q, 8, &t) != std::size_t(-1) || q != arr + 1 ||
      buf[0] != 'a')
    return 2;
  if (std::mbrtowc(w, "\xc2", 1, &u) != std::size_t(-2) || std::mbsinit(&u))
    return 3;
  return std::mbrtowc(w, nullptr, 0, &u) == std::size_t(-1) && errno == EILSEQ
             ? 42
             : 4;
}
