/* cf-test
purpose = "Reject invalid UTF-16 and UTF-8 while returning a partial result for an incomplete pair."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
int main() {
  std::codecvt_utf16<char32_t> cv;
  std::mbstate_t st{};
  const char *next;
  char32_t b[4], *written;
  const char *src = "\xd8\x00\x00\x41";
  if (cv.in(st, src, src + 2, next, b, b + 4, written) !=
          std::codecvt_base::partial ||
      next != src)
    return 1;
  if (cv.in(st, src, src + 4, next, b, b + 4, written) !=
          std::codecvt_base::error ||
      next != src)
    return 2;
  std::codecvt_utf8<char32_t> u;
  src = "\xf4\x90";
  if (u.in(st, src, src + 2, next, b, b + 4, written) !=
          std::codecvt_base::error ||
      next != src)
    return 3;
  return 42;
}
