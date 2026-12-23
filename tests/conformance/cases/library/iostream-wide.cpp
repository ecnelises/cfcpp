/* cf-test
purpose = "Read wide input and print the result through wide standard output."
clauses = ["wide.stream.objects","istream.formatted.arithmetic"]
mode = "run"
result = 42
hosted = true
stdin = "wide 42"
stdout = "wide = 42\n"
*/
#include <cstdio>
#include <iostream>
#include <string>
int main() {
  int answer = 0;
  std::wstring name;
  std::wcin >> name >> answer;
  std::wcout << name << L" = " << answer << L'\n';
  return answer;
}
