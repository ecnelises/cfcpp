/* cf-test
purpose = "Keep decoded lookahead intact through a putback and stream buffer copy."
clauses = ["wide.stream.objects","istream.unformatted"]
mode = "run"
result = 42
hosted = true
stdin = "界好🌏"
stdout = "界好🌏"
profile = "wide-utf8"
*/
#include <iostream>
#include <string>
int main() {
  auto c = std::wcin.peek();
  if (c != L'界' || std::wcin.get() != c)
    return 1;
  std::wcin.unget();
  if (std::wcin.peek() != c)
    return 2;
  std::wcout << std::wcin.rdbuf();
  return std::wcin.peek() == std::char_traits<wchar_t>::eof() ? 42 : 3;
}
