/* cf-test
purpose = "Convert narrow and wide strings through the C compatibility header."
clauses = ["cstdlib.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <locale.h>
#include <stdlib.h>
int main() {
  setlocale(LC_ALL, "C.UTF-8");
  if (mblen(nullptr, 1) || wctomb(nullptr, 0) || mbtowc(nullptr, nullptr, 1))
    return 1;
  const char src[] = "\xce\xa9x";
  wchar_t w[4];
  char out[4];
  if (mblen(src, 2) != 2 || mblen(src, 1) != -1 || mbtowc(w, src, 2) != 2 ||
      w[0] != L'\u03a9')
    return 2;
  if (wctomb(out, w[0]) != 2 || std::memcmp(out, src, 2))
    return 3;
  if (mbstowcs(nullptr, src, 0) != 2 || mbstowcs(w, src, 4) != 2 || w[2])
    return 4;
  return wcstombs(out, w, 4) == 3 && !std::strcmp(src, out) ? 42 : 5;
}
