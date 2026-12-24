/* cf-test
purpose = "Handle empty input and a null source or destination without overwriting an unrelated unit."
clauses = ["cuchar.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <cuchar>
#include <cwchar>
int main() {
  char32_t c = 42;
  char16_t a = 42;
  char8_t b = 42;
  std::mbstate_t s{};
  if (std::mbrtoc32(&c, nullptr, 0, &s) || std::mbrtoc16(&a, nullptr, 0, &s) ||
      std::mbrtoc8(&b, nullptr, 0, &s))
    return 1;
  if (c != 42 || a != 42 || b != 42)
    return 2;
  if (std::c8rtomb(nullptr, 0xff, &s) != 1 ||
      std::c16rtomb(nullptr, 0xd800, &s) != 1 ||
      std::c32rtomb(nullptr, 0x110000, &s) != 1)
    return 3;
  if (std::mbrtoc8(&b, "", 1, &s) || b != 0 || !std::mbsinit(nullptr))
    return 4;
  return std::mbrtoc16(&a, "", 0, &s) == std::size_t(-2) ? 42 : 5;
}
