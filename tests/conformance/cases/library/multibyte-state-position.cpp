/* cf-test
purpose = "Recover a split multibyte sequence from a stream position after clearing the original state."
clauses = ["c.mb.wcs", "fpos.members"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cwchar>
#include <cuchar>
#include <ios>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  std::mbstate_t a{};
  char32_t x = 0;
  if (std::mbrtoc32(nullptr, "\xf0\x9f", 2, &a) != std::size_t(-2))
    return 1;
  std::streampos pos(5);
  pos.state(a);
  a = {};
  auto b = pos.state();
  return std::mbrtoc32(&x, "\x98\x80", 2, &b) == 2 && x == 0x1f600 &&
                 std::mbsinit(&b)
             ? 42
             : 2;
}
