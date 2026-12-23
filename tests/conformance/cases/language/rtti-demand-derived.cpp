/* cf-test
purpose = "Check typeid after completing a derived class before the use."
clauses = ["expr.typeid","temp.inst"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>
template <class T> struct Base {
  virtual ~Base() = default;
};
struct D : Base<int> {};
bool is_base(Base<int> &b) { return typeid(b) == typeid(Base<int>); }
int main() {
  D d;
  return is_base(d) ? 1 : 42;
}
