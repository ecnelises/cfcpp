/* cf-test
purpose = "Restore a binary stream position and change direction after a positioning call."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  std::FILE *f = std::tmpfile();
  if (!f)
    return 1;
  char buf[BUFSIZ];
  if (std::setvbuf(f, buf, _IOFBF, sizeof(buf)))
    return 2;
  if (std::fputs("abcde", f) < 0 || std::fflush(f) || std::ftell(f) != 5L)
    return 3;
  if (std::fseek(f, -3L, SEEK_CUR))
    return 4;
  std::fpos_t p{};
  if (std::fgetpos(f, &p) || std::getc(f) != 'c')
    return 5;
  if (std::fseek(f, -1L, SEEK_END) || std::getc(f) != 'e' ||
      std::getc(f) != EOF)
    return 6;
  if (std::fsetpos(f, &p) || std::feof(f) || std::ftell(f) != 2L ||
      std::getc(f) != 'c')
    return 7;
  if (std::fseek(f, 4L, SEEK_SET) || std::putc('!', f) != '!')
    return 8;
  std::rewind(f);
  if (std::fseek(f, 4L, SEEK_SET) || std::fgetc(f) != '!')
    return 9;
  return !std::fclose(f) ? 42 : 10;
}
