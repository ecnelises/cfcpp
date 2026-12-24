/* cf-test
purpose = "Pass partially consumed lists to wide string input and output functions."
clauses = ["cwchar.syn", "c.files", "cstdarg.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdarg>
#include <cwchar>
int print(wchar_t *s, int n, ...) {
  std::va_list args;
  va_start(args, n);
  int width = va_arg(args, int);
  int k = std::vswprintf(s, width, L"%ls %d", args);
  va_end(args);
  return k;
}
int scan(const wchar_t *s, int n, ...) {
  std::va_list args;
  va_start(args, n);
  int k = std::vswscanf(s, L"%2ls %d", args);
  va_end(args);
  return k;
}
int main() {
  wchar_t b[32], name[4];
  int x = 0;
  if (print(b, 3, 32, L"id", 42) != 5 || scan(b, 2, name, &x) != 2 ||
      std::wcscmp(name, L"id"))
    return 1;
  return x;
}
