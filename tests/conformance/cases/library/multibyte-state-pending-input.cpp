/* cf-test
purpose = "Complete identical three-byte prefixes with two different trailing units."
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
  char x[4], y[4];
  for (char8_t c : u8"\xf0\x9f\x98") {
    if (!c)
      break;
    if (std::c8rtomb(x, c, &a) != 0)
      return 1;
  }
  auto b = a;
  if (std::c8rtomb(x, 0x80, &a) != 4 || std::c8rtomb(y, 0x81, &b) != 4)
    return 2;
  return (unsigned char)x[3] == 0x80 && (unsigned char)y[3] == 0x81 ? 42 : 3;
}
