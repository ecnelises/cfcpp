/* cf-test
purpose = "Read standard input with a forwarded list and print through forwarded and direct functions."
clauses = ["cwchar.syn", "c.files", "cstdarg.syn"]
mode = "run"
result = 42
hosted = true
stdout = "12+30\n"
stdin = "12 30"
*/
#include <cstdarg>
#include <cwchar>
int run(bool write, const wchar_t *fmt, ...) {
  std::va_list a;
  va_start(a, fmt);
  int n = write ? std::vwprintf(fmt, a) : std::vwscanf(fmt, a);
  va_end(a);
  return n;
}
int main() {
  int x, y;
  if (run(false, L"%d", &x) != 1 || std::wscanf(L" %d", &y) != 1)
    return 1;
  if (run(true, L"%d+", x) != 3 || std::wprintf(L"%d\n", y) != 3)
    return 2;
  return x + y;
}
