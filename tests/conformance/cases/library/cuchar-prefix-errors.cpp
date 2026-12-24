/* cf-test
purpose = "Reject invalid initial bytes and impossible UTF-8 prefixes as soon as they occur."
clauses = ["cuchar.syn", "c.mb.wcs", "cerrno.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <clocale>
#include <cuchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  const char *bad[] = {"\xc0",     "\x80",     "\xc1",     "\xe0\x9f",
                       "\xed\xa0", "\xf0\x8f", "\xf4\x90", "\xf5",
                       "\xff",     "\xe2!",    "\xe2\x82!"};
  int size[] = {1, 1, 1, 2, 2, 2, 2, 1, 1, 2, 3};
  for (int i = 0; i < 11; i++) {
    std::mbstate_t state{};
    errno = 0;
    if (std::mbrtoc32(nullptr, bad[i], size[i], &state) != std::size_t(-1) ||
        errno != EILSEQ)
      return i + 1;
  }
  return 42;
}
