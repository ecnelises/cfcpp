/* cf-test
purpose = "Read a signed long double from a wide string with a suffix."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::size_t i = 77;
  long double x = std::stold(L"-4.2e1!", &i);
  return x == -42.0L && i == 6 ? 42 : 0;
}
