/* cf-test
purpose = "Suppress assignments and convert a scanset or a counted field to multibyte characters."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <locale.h>
#include <wchar.h>
int main() {
  setlocale(LC_CTYPE, "C.UTF-8");
  wchar_t w[16]{};
  char b[16]{};
  wchar_t q;
  int k = swscanf(L"  1!\u65e5\u00e9/abc3", L"%*d%lc%l[^/]/%[a-z]", &q, w, b);
  if (k != 3 || q != '!' || wcscmp(w, L"\u65e5\u00e9") || std::strcmp(b, "abc"))
    return 1;
  if (swscanf(w, L"%2c", b) != 1 || std::memcmp(b, "\xe6\x97\xa5\xc3\xa9", 5))
    return 2;
  return 42;
}
