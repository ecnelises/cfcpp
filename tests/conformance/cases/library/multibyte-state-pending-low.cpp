/* cf-test
purpose = "Copy the pending second UTF-16 unit and consume it independently."
clauses = ["c.mb.wcs", "cuchar.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cwchar>
#include <cuchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  std::mbstate_t a{};
  char16_t x = 0, y = 0;
  if (std::mbrtoc16(&x, "\xf0\x9f\x98\x80", 4, &a) != 4 || x != 0xd83d)
    return 1;
  auto b = a;
  if (std::mbrtoc16(&x, "x", 1, &a) != std::size_t(-3) ||
      std::mbrtoc16(&y, "y", 1, &b) != std::size_t(-3))
    return 2;
  return x == 0xde00 && y == x && std::mbsinit(&a) && std::mbsinit(&b) ? 42 : 3;
}
