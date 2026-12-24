/* cf-test
purpose = "Complete an initial prefix and emit the pending UTF-8 units without consuming more input."
clauses = ["cuchar.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cstring>
#include <cuchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  std::mbstate_t s{}, t{};
  char out[4];
  const char *str = "\xf0\x9f\x98\x80";
  char8_t unit;
  if (std::mbrtoc8(&unit, str, 2, &s) != std::size_t(-2))
    return 1;
  if (std::mbrtoc8(&unit, str + 2, 2, &s) != 2)
    return 2;
  for (int i = 0; i < 4; ++i) {
    if (i && std::mbrtoc8(&unit, "?", 1, &s) != std::size_t(-3))
      return 3;
    if (unit != static_cast<unsigned char>(str[i]))
      return 4;
    if (std::c8rtomb(out, unit, &t) != (i == 3 ? 4u : 0u))
      return 5;
  }
  return std::memcmp(out, str, 4) ? 6 : 42;
}
