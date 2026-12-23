/* cf-test
purpose = "Read a pushed character from standard input through vscanf."
clauses = ["cstdio.syn","cstdarg.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <cstdarg>
int read_stdin(const char *fmt, ...) {
  std::va_list ap;
  va_start(ap, fmt);
  int n = std::vscanf(fmt, ap);
  va_end(ap);
  return n;
}
int main() {
  if (std::ungetc('Z', stdin) != 'Z')
    return 1;
  char c = 0;
  return read_stdin("%c", &c) == 1 && c == 'Z' ? 42 : 2;
}
