/* cf-test
purpose = "Inspect polymorphism when applying typeid to a class glvalue."
clauses = ["temp.inst","expr.typeid"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>
template <class T> struct Base {
  virtual ~Base() = default;
};
bool is_base(Base<int> &b) { return typeid(b) == typeid(Base<int>); }
struct D : Base<int> {};
int main() {
  D d;
  return is_base(d) ? 1 : 42;
}
