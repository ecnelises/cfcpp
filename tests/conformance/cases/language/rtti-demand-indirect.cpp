/* cf-test
purpose = "A dereferenced pointer to a polymorphic class template observes the derived object."
clauses = ["expr.typeid","temp.inst"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>
template <class T> struct Base {
  virtual ~Base() = default;
};
bool is_base(Base<int> *b) { return typeid(*b) == typeid(Base<int>); }
struct D : Base<int> {};
int main() {
  D d;
  return is_base(&d) ? 1 : 42;
}
