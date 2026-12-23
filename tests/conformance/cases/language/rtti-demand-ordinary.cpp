/* cf-test
purpose = "Use the dynamic type through a reference to a non-template polymorphic base."
clauses = ["expr.typeid"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>
struct Base {
  virtual ~Base() = default;
};
bool is_base(Base &b) { return typeid(b) == typeid(Base); }
struct D : Base {};
int main() {
  D d;
  return is_base(d) ? 1 : 42;
}
