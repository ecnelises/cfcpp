/* cf-test
purpose = "A virtual member makes a previously uninstantiated base polymorphic."
clauses = ["expr.typeid","temp.inst"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>
template <class T> struct Base {
  virtual int get() { return 0; }
};
bool is_base(Base<int> &b) { return typeid(b) == typeid(Base<int>); }
struct D : Base<int> {};
int main() {
  D d;
  return is_base(d) ? 1 : 42;
}
