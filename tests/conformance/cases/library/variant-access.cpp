/* cf-test
purpose = "Get with the wrong index throws bad_variant_access"
clauses = ["variant.bad.access","variant.get"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> a;
  try {
    return std::get<1>(a);
  } catch (const std::bad_variant_access &) {
    return 42;
  }
}
