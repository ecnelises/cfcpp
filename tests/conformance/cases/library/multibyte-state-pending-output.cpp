/* cf-test
purpose = "Read all remaining UTF-8 output from independently copied states."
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
  char8_t x = 0, y = 0;
  if (std::mbrtoc8(&x, "\xf0\x9f\x98\x80", 4, &a) != 4 || x != 0xf0)
    return 1;
  auto b = a;
  for (int i = 1; i <= 3; i++) {
    if (std::mbrtoc8(&x, "", 1, &a) != std::size_t(-3) ||
        std::mbrtoc8(&y, "", 1, &b) != std::size_t(-3) || x != y)
      return 2;
  }
  return x == 0x80 && std::mbsinit(&a) && std::mbsinit(&b) ? 42 : 3;
}
