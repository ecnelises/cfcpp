/* cf-test
purpose = "Explicit-result visitation converts each of the eight possible invocations"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, char> a = 21, b = 10, c = 11;
  return std::visit<int>([](auto i, auto j, auto k) { return i + j + k; }, a, b,
                         c);
}
