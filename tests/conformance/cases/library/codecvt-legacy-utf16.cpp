/* cf-test
purpose = "Emit a little-endian byte order mark and recover a full scalar from a pair."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <cstring>
int main() {
  constexpr auto mode = static_cast<std::codecvt_mode>(
      std::little_endian | std::generate_header | std::consume_header);
  std::codecvt_utf16<char32_t, 0x10ffff, mode> cvt;
  std::mbstate_t st{};
  char32_t text[] = {0x1f30f, '!'};
  const char32_t *done;
  char out[8], *end;
  if (cvt.out(st, text, text + 2, done, out, out + 8, end) !=
          std::codecvt_base::ok ||
      done != text + 2 || end != out + 8)
    return 1;
  if (std::memcmp(out, "\xff\xfe\x3c\xd8\x0f\xdf!\0", 8))
    return 2;
  char32_t target[4], *written;
  const char *next;
  if (cvt.in(st, out, end, next, target, target + 2, written) !=
          std::codecvt_base::ok ||
      written != target + 2 || target[0] != text[0] || target[1] != '!')
    return 3;
  return 42;
}
