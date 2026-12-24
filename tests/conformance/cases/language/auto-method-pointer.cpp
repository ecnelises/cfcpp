/* cf-test
purpose = "Match the signature before using a deduced member function pointer."
clauses = ["dcl.type.auto.deduct", "dcl.ptr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Value {
  int n;
  long sum(int i) const { return n + i; }
};
int main() {
  Value v{12};
  auto (Value::*method)(int) const = &Value::sum;
  static_assert(std::is_same_v<decltype(method), long (Value::*)(int) const>);
  return (v.*method)(30);
}
