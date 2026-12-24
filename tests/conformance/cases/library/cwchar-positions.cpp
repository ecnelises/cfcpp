/* cf-test
purpose = "Discard wide pushback on a successful position change."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
#include <cwchar>
int main() {
  auto f = std::tmpfile();
  std::fpos_t p;
  if (!f || std::fputws(L"ab", f) < 0)
    return 1;
  std::rewind(f);
  if (std::fgetwc(f) != 'a' || std::fgetpos(f, &p))
    return 2;
  if (std::getwc(f) != 'b' || std::ungetwc(WEOF, f) != WEOF ||
      std::ungetwc('x', f) != 'x')
    return 3;
  if (std::fsetpos(f, &p) || std::getwc(f) != 'b' || std::fwide(f, 0) <= 0)
    return 4;
  return std::fclose(f) ? 5 : 42;
}
