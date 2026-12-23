/* cf-test
purpose = "Recognize nonfinite spellings case insensitively and stop at the first unmatched character."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::size_t i = 0;
  double a = std::stod("  -Infinite", &i);
  if (i != 6 || !(a < -1e308))
    return 1;
  auto b = std::stof("nan", &i);
  return i == 3 && b != b ? 42 : 2;
}
