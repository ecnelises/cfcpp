/* cf-test
purpose = "Use independent argument lists for formatted output on two standard streams."
clauses = ["cstdio.syn","cstdarg.syn"]
mode = "run"
result = 42
hosted = true
stdout = "A=42 2.5\n"
stderr = "A=42 2.5\n"
*/
#include <cstdio>
#include <cstdarg>
int forward(const char *fmt, ...) {
  std::va_list ap, cp;
  va_start(ap, fmt);
  va_copy(cp, ap);
  int a = std::vprintf(fmt, ap);
  int b = std::vfprintf(stderr, fmt, cp);
  va_end(cp);
  va_end(ap);
  return a == b && a == 9 ? 42 : 1;
}
int main() { return forward("%s%d %.1f\n", "A=", 42, 2.5); }
