/* cf-test
purpose = "Never decode bytes following the specified wide precision."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <clocale>
#include <cwchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  char s[] = "\xe2\x82\xac\xff";
  wchar_t b[4];
  if (std::swprintf(b, 4, L"%.1s", s) != 1 || b[0] != 0x20ac || b[1])
    return 1;
  if (std::swprintf(b, 4, L"%.2s", s) >= 0 || errno != EILSEQ)
    return 2;
  return 42;
}
