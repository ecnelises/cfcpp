/* cf-test
purpose = "Signal encoding errors for invalid scalar values, lone surrogates and malformed unit sequences."
clauses = ["cuchar.syn", "c.mb.wcs", "cerrno.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <clocale>
#include <cuchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  char buf[4];
  std::mbstate_t a{}, b{}, c{}, d{}, e{};
  if (std::c32rtomb(buf, 0xd800, &a) != std::size_t(-1) || errno != EILSEQ)
    return 1;
  if (std::c32rtomb(buf, 0x110000, &b) != std::size_t(-1))
    return 2;
  if (std::c16rtomb(buf, 0xdc00, &c) != std::size_t(-1))
    return 3;
  if (std::c16rtomb(buf, 0xd800, &d) ||
      std::c16rtomb(buf, u'A', &d) != std::size_t(-1))
    return 4;
  if (std::c8rtomb(buf, 0xf4, &e) ||
      std::c8rtomb(buf, 0xbf, &e) != std::size_t(-1))
    return 5;
  return 42;
}
