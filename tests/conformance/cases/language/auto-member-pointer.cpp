/* cf-test
purpose = "Infer the member type in a pointer to data member."
clauses = ["dcl.type.auto.deduct", "dcl.ptr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Value {
  int n;
};
int main() {
  Value v{42};
  auto Value::*field = &Value::n;
  static_assert(std::is_same_v<decltype(field), int Value::*>);
  return v.*field;
}
