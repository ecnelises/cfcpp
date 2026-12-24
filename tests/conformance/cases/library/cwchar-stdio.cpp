/* cf-test
purpose = "Read a wide standard stream and write it back as wide characters."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
stdout = "é!\n"
stdin = "一\n"
*/
#include <clocale>
#include <cwchar>
int main() {
  std::setlocale(LC_CTYPE, "C.UTF-8");
  if (std::getwchar() != L'\u4e00' || std::getwchar() != L'\n' ||
      std::getwchar() != WEOF)
    return 1;
  if (std::putwchar(L'\u00e9') != L'\u00e9' || std::fputws(L"!\n", stdout) < 0)
    return 2;
  return std::fwide(stdin, 0) > 0 && std::fwide(stdout, 0) > 0 ? 42 : 3;
}
