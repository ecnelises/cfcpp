/* cf-test
purpose = "Advance the source only by complete multibyte characters and preserve it during counting."
clauses = ["cwchar.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cstring>
#include <cwchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  std::mbstate_t st{};
  const char src[] = "a\xe2\x82\xac!";
  const char *p = src;
  if (std::mbsrtowcs(nullptr, &p, 0, &st) != 3 || p != src)
    return 1;
  wchar_t w[4]{};
  if (std::mbsrtowcs(w, &p, 2, &st) != 2 || p != src + 4)
    return 2;
  if (std::mbsrtowcs(w + 2, &p, 2, &st) != 1 || p ||
      std::wcscmp(w, L"a\u20ac!"))
    return 3;
  const wchar_t *q = w;
  char bytes[7] = "abcdef";
  if (std::wcsrtombs(nullptr, &q, 0, &st) != 5 || q != w)
    return 4;
  if (std::wcsrtombs(bytes, &q, 3, &st) != 1 || q != w + 1 || bytes[1] != 'b')
    return 5;
  if (std::wcsrtombs(bytes + 1, &q, 5, &st) != 4 || q)
    return 6;
  return std::strcmp(bytes, src) ? 7 : 42;
}
