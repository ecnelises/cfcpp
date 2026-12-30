/* cf-test
purpose = "Finish a shared UTF-8 prefix with different tails in copies of the decoding state."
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
  char32_t x = 0, y = 0;
  if (std::mbrtoc32(&x, "\xe2", 1, &a) != std::size_t(-2))
    return 1;
  auto b = a;
  if (std::mbrtoc32(&x, "\x82\xac", 2, &a) != 2 ||
      std::mbrtoc32(&y, "\x98\x83", 2, &b) != 2)
    return 2;
  return x == 0x20ac && y == 0x2603 && std::mbsinit(&a) && std::mbsinit(&b) ? 42
                                                                            : 3;
}
