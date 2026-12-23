/* cf-test
purpose = "Extract fields and a line remainder from the same standard input."
clauses = ["narrow.stream.objects","istream.formatted.arithmetic","string.io"]
mode = "run"
result = 42
hosted = true
stdin = "value 42 units"
stdout = "value: 42 units\n"
*/
#include <cstdio>
#include <iostream>
#include <string>
int main() {
  int n = 0;
  std::string name, line;
  std::cin >> name >> n;
  std::getline(std::cin, line);
  std::cout << name << ": " << n << line << '\n';
  return n;
}
