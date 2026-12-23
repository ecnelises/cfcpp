/* cf-test
purpose = "Report a truncated UTF-8 sequence on wide input without assigning the destination."
clauses = ["wide.stream.objects","istream.unformatted"]
mode = "run"
result = 42
hosted = true
stdin_hex = "2ac2"
profile = "wide-utf8"
*/
#include <iostream>
#include <string>
int main() {
  if (std::wcin.get() != L'*')
    return 1;
  wchar_t c = L'X';
  std::wcin.get(c);
  return std::wcin.bad() && c == L'X' ? 42 : 2;
}
