/* cf-test
purpose = "Default construction value-initializes the first alternative"
clauses = ["variant.ctor","variant.status"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> x;
  return x.index() + std::get<0>(x) + 42;
}
