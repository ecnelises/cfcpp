/* cf-test
purpose = "Recognize the binary prefixes of the C 2024 integer conversion functions."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <string>
int main() {
  std::size_t n = 0;
  return std::stoi("-0b101010!", &n, 0) == -42 && n == 9 &&
                 std::stoul(L"0B101010", &n, 2) == 42 && n == 8
             ? 42
             : 1;
}
