/* cf-test
purpose = "Copy a partially consumed list for bounded and unbounded string output."
clauses = ["cstdio.syn","cstdarg.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <cstdarg>
int forward(const char *fmt, ...) {
  char a[12]{}, b[5]{};
  std::va_list ap, cp;
  va_start(ap, fmt);
  int first = va_arg(ap, int);
  va_copy(cp, ap);
  int x = std::vsprintf(a, fmt, ap);
  int y = std::vsnprintf(b, sizeof(b), fmt, cp);
  va_end(cp);
  va_end(ap);
  return first == 17 && x == y && x == 7 && a[6] == '2' && b[3] == 'd' && !b[4]
             ? 42
             : 1;
}
int main() { return forward("%s:%d", 17, "abcd", 42); }
