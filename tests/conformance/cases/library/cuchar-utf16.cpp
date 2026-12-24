/* cf-test
purpose = "Keep a pending low surrogate across an empty input buffer."
clauses = ["cuchar.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <locale.h>
#include <uchar.h>
int main() {
  setlocale(LC_CTYPE, "C.utf8");
  mbstate_t s{}, t{};
  char out[4];
  const char *str = "\xf0\x9f\x98\x80";
  char16_t unit;
  if (mbrtoc16(&unit, str, 4, &s) != 4 || unit != 0xd83d)
    return 1;
  if (c16rtomb(out, unit, &t) != 0)
    return 2;
  if (mbrtoc16(&unit, "", 0, &s) != size_t(-3) || unit != 0xde00)
    return 3;
  if (c16rtomb(out, unit, &t) != 4)
    return 4;
  return std::memcmp(out, str, 4) ? 5 : 42;
}
