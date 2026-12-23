/* cf-test
purpose = "Push back one character after EOF and discard pushed characters on rewind."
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
  if (std::putc('A', f) != 'A')
    return 2;
  std::rewind(f);
  if (std::fgetc(f) != 'A' || std::getc(f) != EOF || !std::feof(f))
    return 3;
  if (std::ungetc(EOF, f) != EOF || std::ungetc('B', f) != 'B' || std::feof(f))
    return 4;
  if (std::fgetc(f) != 'B' || std::ungetc('C', f) != 'C')
    return 5;
  std::rewind(f);
  return std::getc(f) == 'A' && !std::fclose(f) ? 42 : 6;
}
