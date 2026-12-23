/* cf-test
purpose = "Alias and expression refer to one class descriptor after completion."
clauses = ["temp.inst","expr.typeid"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>
template <class T> struct X {
  T value;
};
using A = X<int>;
int main() {
  A a{2};
  return typeid(A) == typeid(a) ? 42 : 1;
}
