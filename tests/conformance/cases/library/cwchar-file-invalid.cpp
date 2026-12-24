/* cf-test
purpose = "Record invalid external input as a conversion error and clear it on rewind."
clauses = ["cwchar.syn", "c.files", "cerrno.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <clocale>
#include <cstdio>
#include <cwchar>
int main() {
  const char *name = "wide-bad-sequence.bin";
  auto f = std::fopen(name, "wb");
  if (!f || std::fputs("a\xe2\x82", f) < 0 || std::fclose(f))
    return 1;
  std::setlocale(LC_CTYPE, "C.UTF-8");
  f = std::fopen(name, "rb");
  if (!f || std::getwc(f) != 'a' || std::getwc(f) != WEOF || !std::ferror(f) ||
      errno != EILSEQ)
    return 2;
  std::rewind(f);
  if (std::ferror(f) || std::getwc(f) != 'a')
    return 3;
  return std::fclose(f) || std::remove(name) ? 4 : 42;
}
