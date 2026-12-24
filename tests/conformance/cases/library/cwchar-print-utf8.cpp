/* cf-test
purpose = "Measure multibyte text in wide characters and print alternate floating forms."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
stdout = "é! é日+1.5 0x1.p+0"
*/
#include <locale.h>
#include <wchar.h>
int main() {
  setlocale(LC_CTYPE, "C.UTF-8");
  wchar_t buf[64];
  const char *str = "\xc3\xa9\xe6\x97\xa5";
  int n =
      swprintf(buf, 64, L"%.*s%lc%3s%+g %#.0a", 1, str, L'!', str, 1.5, 1.0);
  if (n < 0)
    return 1;
  wprintf(L"%ls", buf);
  return wcscmp(buf, L"\xe9! \xe9\u65e5+1.5 0x1.p+0") ? 2 : 42;
}
