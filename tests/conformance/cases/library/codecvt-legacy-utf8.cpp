/* cf-test
purpose = "Convert a supplementary plane scalar and a trailing basic character."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <cstring>
int main() {
  std::codecvt_utf8<char32_t> cvt;
  std::mbstate_t st{};
  const char *bytes = "\xf0\x9f\x8c\x8f!";
  const char *next;
  char32_t dest[4], *written;
  if (cvt.in(st, bytes, bytes + 5, next, dest, dest + 2, written) !=
          std::codecvt_base::ok ||
      written != dest + 2 || dest[0] != 0x1f30f || dest[1] != '!')
    return 1;
  const char32_t *done;
  char out[8], *end;
  if (cvt.out(st, dest, written, done, out, out + 8, end) !=
          std::codecvt_base::ok ||
      done != written || end != out + 5)
    return 2;
  return std::memcmp(bytes, out, 5) ? 3 : 42;
}
