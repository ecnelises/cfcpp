/* cf-test
purpose = "Pass an input string and a list of destination pointers to vsscanf."
clauses = ["cstdio.syn","cstdarg.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <cstdarg>
int read_line(const char *s, const char *fmt, ...) {
  std::va_list ap;
  va_start(ap, fmt);
  int n = std::vsscanf(s, fmt, ap);
  va_end(ap);
  return n;
}
int main() {
  int n = 0;
  char c = 0;
  return read_line("42x", "%d%c", &n, &c) == 2 && c == 'x' ? n : 1;
}
