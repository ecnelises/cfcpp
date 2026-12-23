/* cf-test
purpose = "Decode base 36 and signed binary input from a wide string."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::size_t i = 99;
  auto u = std::stoul(L" Z.", &i, 36);
  if (u != 35 || i != 2)
    return 1;
  return std::stoll(L" -101010", &i, 2) == -42 && i == 8 ? 42 : 2;
}
