/* cf-test
purpose = "Avoid splitting a UTF-16 pair across two destination ranges."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
int main() {
  std::codecvt_utf8_utf16<char32_t> cv;
  std::mbstate_t s{};
  const char *p = "!\xf0\x9f\x8c\x8f";
  const char *next;
  char32_t out[3], *end;
  if (cv.length(s, p, p + 5, 2) != 1 || cv.length(s, p, p + 5, 3) != 5)
    return 1;
  if (cv.in(s, p, p + 5, next, out, out + 2, end) !=
          std::codecvt_base::partial ||
      next != p + 1 || end != out + 1)
    return 2;
  if (cv.in(s, p + 1, p + 5, next, out + 1, out + 3, end) !=
          std::codecvt_base::ok ||
      end != out + 3)
    return 3;
  if (out[1] != 0xd83c || out[2] != 0xdf0f)
    return 4;
  const char32_t *done;
  char b[5], *last;
  if (cv.out(s, out, out + 3, done, b, b + 4, last) !=
          std::codecvt_base::partial ||
      last != b + 1 || done != out + 1)
    return 5;
  return 42;
}
