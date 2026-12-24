/* cf-test
purpose = "Consume exactly a partial scalar across three input buffers."
clauses = ["cuchar.syn", "c.mb.wcs"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cstring>
#include <cuchar>
#include <cwchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  std::mbstate_t state{};
  const char bytes[] = "\xf4\x8f\xbf\xbf!";
  char32_t c = 0;
  if (std::mbrtoc32(&c, bytes, 1, &state) != std::size_t(-2) ||
      std::mbsinit(&state))
    return 1;
  auto copy = state;
  if (std::mbrtoc32(&c, bytes + 1, 1, &state) != std::size_t(-2))
    return 2;
  if (std::mbrtoc32(&c, bytes + 2, 3, &state) != 2 || c != 0x10ffff ||
      !std::mbsinit(&state))
    return 3;
  if (std::mbrtoc32(&c, bytes + 1, 3, &copy) != 3 || c != 0x10ffff)
    return 4;
  char buf[4];
  return std::c32rtomb(buf, c, &copy) == 4 && !std::memcmp(buf, bytes, 4) ? 42
                                                                          : 5;
}
