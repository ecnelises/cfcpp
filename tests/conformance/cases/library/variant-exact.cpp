/* cf-test
purpose = "Overload resolution favors an exact match over a widening conversion"
clauses = ["variant.ctor","over.match.best"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<long, int, char> x = 42;
  return std::get<int>(x);
}
