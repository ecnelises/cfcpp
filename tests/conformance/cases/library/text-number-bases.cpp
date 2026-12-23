/* cf-test
purpose = "Recognize whitespace, sign, hexadecimal and octal prefixes with an exact end index."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::size_t i = 99;
  int a = std::stoi(" \t-0x2a!", &i, 0);
  if (a != -42 || i != 7)
    return 1;
  return std::stol("+052z", &i, 0) == 42 && i == 4 ? 42 : 2;
}
