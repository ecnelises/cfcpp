/* cf-test
purpose = "Emit one complete UTF-8 header even when the first scalar needs a second destination."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <cstring>
int main() {
  std::codecvt_utf8<char32_t, 0x10ffff, std::generate_header> cv;
  std::mbstate_t s{};
  char out[7], *written;
  const char32_t data[] = {0x1f30f};
  const char32_t *next;
  if (cv.out(s, data, data + 1, next, out, out + 2, written) !=
          std::codecvt_base::partial ||
      written != out || next != data)
    return 1;
  if (cv.out(s, data, data + 1, next, out, out + 3, written) !=
          std::codecvt_base::partial ||
      written != out + 3 || next != data)
    return 2;
  if (cv.out(s, data, data + 1, next, out + 3, out + 7, written) !=
          std::codecvt_base::ok ||
      written != out + 7 || next != data + 1)
    return 3;
  return !std::memcmp(out, "\xef\xbb\xbf\xf0\x9f\x8c\x8f", 7) ? 42 : 4;
}
