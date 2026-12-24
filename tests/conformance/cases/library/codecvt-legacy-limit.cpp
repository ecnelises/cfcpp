/* cf-test
purpose = "Stop input, output and length at the facet's configured maximum."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
int main() {
  std::codecvt_utf8<char32_t, 0x7ff> cv;
  std::mbstate_t st{};
  const char *next;
  char32_t b[4], *written;
  const char *src = "\xdf\xbf\xe0\xa0\x80";
  if (cv.length(st, src, src + 5, 4) != 2)
    return 1;
  if (cv.in(st, src, src + 5, next, b, b + 4, written) !=
          std::codecvt_base::error ||
      next != src + 2 || b[0] != 0x7ff)
    return 2;
  const char32_t *done;
  char bytes[8], *last;
  b[1] = 0x800;
  if (cv.out(st, b, b + 2, done, bytes, bytes + 8, last) !=
          std::codecvt_base::error ||
      done != b + 1 || last != bytes + 2)
    return 3;
  return !cv.always_noconv() && cv.encoding() == 0 && cv.max_length() >= 2 ? 42
                                                                           : 4;
}
