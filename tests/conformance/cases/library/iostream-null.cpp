/* cf-test
purpose = "Copy a block with embedded zero bytes through the standard streams."
clauses = ["narrow.stream.objects","istream.unformatted"]
mode = "run"
result = 42
hosted = true
stdin = "x\u0000yz"
stdout = "x\u0000yz"
*/
#include <cstdio>
#include <iostream>
#include <string>
int main() {
  char data[4]{};
  std::cin.read(data, 4);
  std::cout.write(data, std::cin.gcount());
  return std::cin.good() && std::cin.gcount() == 4 ? 42 : 1;
}
