/* cf-test
purpose = "Make C and C++ input and output share one sequential position."
clauses = ["narrow.stream.objects","ios.members.static"]
mode = "run"
result = 42
hosted = true
stdin = "42!y"
stdout = "42!y\n"
*/
#include <cstdio>
#include <iostream>
#include <string>
int main() {
  int a = 0;
  std::cin >> a;
  int c = std::getchar();
  std::cout << a;
  std::putchar(c);
  char b = 0;
  std::cin.get(b);
  std::cout << b << '\n';
  return a;
}
