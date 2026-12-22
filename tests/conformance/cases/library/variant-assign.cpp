/* cf-test
purpose = "Converting assignment updates an active value and can select a different alternative"
clauses = ["variant.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> x;
  x = 2L;
  x = 40L;
  if (x.index() != 1)
    return 0;
  x = 42;
  return std::get<0>(x);
}
