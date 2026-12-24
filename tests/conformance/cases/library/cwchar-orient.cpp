/* cf-test
purpose = "Clear conversion errors, drop pushed input on seek and reset orientation on close."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <stdio.h>
#include <wchar.h>
int main() {
  auto f = tmpfile();
  if (fputwc(L'\u00e9', f) != WEOF || errno != EILSEQ || !ferror(f))
    return 1;
  clearerr(f);
  if (ferror(f) || fwide(f, -1) <= 0)
    return 2;
  if (fputwc(L'Z', f) != L'Z')
    return 3;
  rewind(f);
  if (ungetwc('!', f) != '!')
    return 4;
  if (fseek(f, 0, SEEK_SET) || fgetwc(f) != 'Z')
    return 5;
  fclose(f);
  f = tmpfile();
  if (fwide(f, 0) != 0 || fprintf(f, "%d", 1) != 1 || fwide(f, 1) >= 0)
    return 6;
  return fclose(f) ? 7 : 42;
}
