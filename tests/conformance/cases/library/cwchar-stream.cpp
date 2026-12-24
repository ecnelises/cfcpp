/* cf-test
purpose = "Latch encoding at first wide orientation and allow pushback after end of file."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cwchar>
int main() {
  auto f = std::tmpfile();
  if (!f || std::fwide(f, 0) != 0)
    return 1;
  std::setlocale(LC_CTYPE, "C.UTF-8");
  if (std::fwide(f, 10) <= 0)
    return 2;
  std::setlocale(LC_CTYPE, "C");
  if (std::fputws(L"\u4e00\u00e9\n", f) < 0 || std::putwc(L'!', f) != L'!')
    return 3;
  std::rewind(f);
  wchar_t buf[8];
  if (!std::fgetws(buf, 8, f) || std::wcscmp(buf, L"\u4e00\u00e9\n"))
    return 4;
  if (std::getwc(f) != '!' || std::getwc(f) != WEOF || !std::feof(f))
    return 5;
  if (std::ungetwc(L'\u00e9', f) != L'\u00e9' || std::feof(f))
    return 6;
  if (std::getwc(f) != L'\u00e9' || std::ferror(f))
    return 7;
  return std::fclose(f) ? 8 : 42;
}
