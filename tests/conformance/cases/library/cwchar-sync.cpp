/* cf-test
purpose = "Share lookahead and orientation between synchronized C and C++ wide streams."
clauses = ["cwchar.syn", "c.files", "wide.stream.objects"]
mode = "run"
result = 42
hosted = true
profile = "wide-utf8"
stdout = "é!"
stdin = "一!A"
*/
#include <cwchar>
#include <iostream>
int main() {
  if (std::wcin.peek() != L'\u4e00' || std::fwide(stdin, 0) <= 0)
    return 1;
  if (std::getwchar() != L'\u4e00' || std::wcin.get() != L'!')
    return 2;
  if (std::wcin.peek() != L'A')
    return 3;
  std::wcin.unget();
  if (std::getwchar() != L'!' || std::wcin.get() != L'A')
    return 4;
  if (std::ungetwc('B', stdin) != 'B' || std::wcin.get() != L'B')
    return 5;
  std::wcout << L'\u00e9';
  if (std::fwide(stdout, 0) <= 0 || std::putwchar(L'!') != L'!')
    return 6;
  return 42;
}
