/* cf-test
purpose = "Keep an input byte order selected by the header across successive calls."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
int main() {
  std::codecvt_utf16<char32_t, 0x10ffff, std::consume_header> cv;
  std::mbstate_t s{};
  const char *p = "\xff\xfe\x41\x00\xff\xfe\x2a\x00";
  const char *next;
  char32_t out[4], *end;
  if (cv.in(s, p, p + 1, next, out, out + 4, end) !=
          std::codecvt_base::partial ||
      next != p)
    return 1;
  if (cv.in(s, p, p + 4, next, out, out + 4, end) != std::codecvt_base::ok ||
      next != p + 4 || out[0] != 'A')
    return 2;
  if (cv.in(s, p + 4, p + 8, next, out, out + 4, end) !=
          std::codecvt_base::ok ||
      end != out + 2 || out[0] != 0xfeff)
    return 3;
  return int(out[1]);
}
