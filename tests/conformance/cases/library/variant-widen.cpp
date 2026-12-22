/* cf-test
purpose = "A promotion to int wins over a conversion to long"
clauses = ["variant.ctor","over.ics.rank"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  short n = 42;
  std::variant<long, int> x = n;
  return std::get<1>(x);
}
