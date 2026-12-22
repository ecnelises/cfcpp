/* cf-test
purpose = "The type tag constructs the unique matching alternative in place"
clauses = ["variant.ctor","variant.get"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long, char> x(std::in_place_type<long>, 42L);
  return std::holds_alternative<long>(x) ? std::get<1>(x) : 1;
}
