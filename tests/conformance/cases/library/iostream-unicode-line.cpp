/* cf-test
purpose = "Round-trip UTF-8 through a wide line including a supplementary code point."
clauses = ["wide.stream.objects","string.io"]
mode = "run"
result = 42
hosted = true
stdin = "水🌍é\n"
stdout = "水🌍é!"
profile = "wide-utf8"
*/
#include <iostream>
#include <string>
int main() {
  std::wstring s;
  if (!std::getline(std::wcin, s) || s != L"水🌍é")
    return 1;
  std::wcout << s << L'!';
  return std::wcout ? 42 : 2;
}
