/* cf-test
purpose = "A contained nullptr_t is distinct from an empty wrapper"
clauses = ["any.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = nullptr;
  return a.has_value() && a.type() == typeid(std::nullptr_t) &&
                 std::any_cast<std::nullptr_t>(a) == nullptr
             ? 42
             : 1;
}
