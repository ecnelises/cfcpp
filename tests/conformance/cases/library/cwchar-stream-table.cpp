/* cf-test
purpose = "Keep independent orientation and pushback state for many open streams."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <cwchar>
int main() {
  std::FILE *files[10]{};
  for (int i = 0; i < 10; i++) {
    auto f = std::tmpfile();
    if (!f || std::fwide(f, 0))
      return 1;
    files[i] = f;
    if (i % 2)
      std::putc('a' + i, f);
    else
      std::putwc(L'A' + i, f);
    std::rewind(f);
  }
  for (int i = 9; i >= 0; i--) {
    auto f = files[i];
    if (i % 2) {
      if (std::fwide(f, 1) >= 0 || std::getc(f) != 'a' + i)
        return 2;
    } else if (std::fwide(f, -1) <= 0 || std::getwc(f) != L'A' + i)
      return 3;
    if (std::fclose(f))
      return 4;
  }
  return 42;
}
