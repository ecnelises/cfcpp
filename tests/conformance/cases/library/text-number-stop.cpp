/* cf-test
purpose = "Stop at an embedded null or an incomplete hexadecimal prefix."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s("42\0A", 4);
  std::size_t idx = 0;
  return std::stoi(s, &idx, 16) == 66 && idx == 2 &&
                 std::stoi("0x!", &idx, 0) == 0 && idx == 1
             ? 42
             : 1;
}
