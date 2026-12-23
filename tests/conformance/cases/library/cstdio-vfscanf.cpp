/* cf-test
purpose = "Read a formatted field through a va_list from a rewound file."
clauses = ["cstdio.syn","cstdarg.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <cstdarg>
int read_file(std::FILE *f, const char *fmt, ...) {
  std::va_list ap;
  va_start(ap, fmt);
  int n = std::vfscanf(f, fmt, ap);
  va_end(ap);
  return n;
}
int main() {
  auto f = std::tmpfile();
  if (!f)
    return 1;
  if (std::fprintf(f, "%d", 42) != 2)
    return 2;
  std::rewind(f);
  int x = 0;
  return read_file(f, "%d", &x) == 1 && !std::fclose(f) ? x : 3;
}
