/* cf-test
purpose = "Complete a copied high surrogate with different trailing surrogates."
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
  if (std::c16rtomb(x, 0xd83d, &a) != 0)
    return 1;
  auto b = a;
  if (std::c16rtomb(x, 0xde00, &a) != 4 || std::c16rtomb(y, 0xde01, &b) != 4)
    return 2;
  return (unsigned char)x[3] == 0x80 && (unsigned char)y[3] == 0x81 &&
                 std::mbsinit(&a) && std::mbsinit(&b)
             ? 42
             : 3;
}
