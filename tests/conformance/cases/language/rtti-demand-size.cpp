/* cf-test
purpose = "A prior size query preserves dynamic type identification."
clauses = ["expr.typeid","temp.inst"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>
template <class T> struct Base {
  virtual ~Base() = default;
};
static_assert(sizeof(Base<int>) > 0);
bool is_base(Base<int> &b) { return typeid(b) == typeid(Base<int>); }
struct D : Base<int> {};
int main() {
  D d;
  return is_base(d) ? 1 : 42;
}
