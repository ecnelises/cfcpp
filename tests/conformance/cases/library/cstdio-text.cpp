/* cf-test
purpose = "Read newline-terminated and final lines, check EOF and clear the indicators."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  auto f = std::tmpfile();
  if (!f)
    return 1;
  std::setbuf(f, nullptr);
  if (std::fputs("ab\ncd", f) < 0 || std::fputc('e', f) != 'e' ||
      std::putc('f', f) != 'f')
    return 2;
  std::rewind(f);
  char buf[8]{};
  if (std::fgets(buf, 8, f) != buf || buf[2] != '\n' || buf[3] != 0)
    return 3;
  if (std::getc(f) != 'c' || std::fgetc(f) != 'd' || std::fgetc(f) != 'e')
    return 4;
  if (!std::fgets(buf, 8, f) || buf[0] != 'f' || buf[1] != 0 || !std::feof(f))
    return 5;
  if (std::fgets(buf, 8, f) || std::ferror(f))
    return 6;
  std::clearerr(f);
  return !std::feof(f) && !std::fclose(f) ? 42 : 7;
}
