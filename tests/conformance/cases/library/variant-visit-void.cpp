/* cf-test
purpose = "An explicit void result discards the visitor return value"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  int n = 1;
  std::variant<int, long> x = 41;
  std::visit<void>(
      [&n](auto a) {
        n += a;
        return 2;
      },
      x);
  return n;
}
