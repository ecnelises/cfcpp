/* cf-test
purpose = "Read hexadecimal and decimal real inputs and report the index after the exponent."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::size_t i = 77;
  float x = std::stof(" -0x1.5p+5!", &i);
  if (x != -42 || i != 10)
    return 1;
  double y = std::stod(L"  +4.2e1foo", &i);
  return y == 42.0 && i == 8 ? 42 : 2;
}
