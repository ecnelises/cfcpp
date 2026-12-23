/* cf-test
purpose = "Look ahead repeatedly without taking a character from standard input."
clauses = ["narrow.stream.objects","istream.unformatted"]
mode = "run"
result = 42
hosted = true
stdin = "ab"
*/
#include <cstdio>
#include <iostream>
#include <string>
int main() {
  if (std::cin.peek() != 'a' || std::cin.peek() != 'a' || std::cin.get() != 'a')
    return 1;
  std::cin.unget();
  return std::cin.get() == 'a' && std::cin.get() == 'b' ? 42 : 2;
}
