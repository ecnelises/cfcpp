/* cf-test
purpose = "Forward wide formatted arguments through a file stream using the va_list functions."
clauses = ["cwchar.syn", "c.files", "cstdarg.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
int transfer(FILE *f, bool write, const wchar_t *format, ...) {
  va_list args;
  va_start(args, format);
  int n = write ? vfwprintf(f, format, args) : vfwscanf(f, format, args);
  va_end(args);
  return n;
}
int main() {
  auto f = tmpfile();
  if (!f || transfer(f, true, L"%d:%lc", 42, L'x') != 4)
    return 1;
  rewind(f);
  int n;
  wchar_t c;
  if (transfer(f, false, L"%d:%lc", &n, &c) != 2 || c != L'x')
    return 2;
  return fclose(f) ? 3 : n;
}
