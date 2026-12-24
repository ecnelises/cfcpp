/* cf-test
purpose = "Reject surrogate code units and supplementary scalars in a UCS-2 internal sequence."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
int main() {
  std::codecvt_utf8<char16_t> cv;
  std::mbstate_t s{};
  const char *p = "\xf0\x9f\x8c\x8f";
  const char *next;
  char16_t out[2], *end;
  if (cv.in(s, p, p + 4, next, out, out + 2, end) != std::codecvt_base::error ||
      next != p || end != out)
    return 1;
  const char16_t bad[] = {0xd83c, 0xdf0f};
  const char16_t *done;
  char bytes[4], *last;
  if (cv.out(s, bad, bad + 2, done, bytes, bytes + 4, last) !=
          std::codecvt_base::error ||
      done != bad || last != bytes)
    return 2;
  return 42;
}
