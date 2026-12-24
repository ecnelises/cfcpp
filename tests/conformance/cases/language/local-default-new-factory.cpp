/* cf-test
purpose = "Instantiate an allocating default argument for a class template"
clauses = ["dcl.fct.default", "expr.new", "basic.def.odr"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
struct X {
  int n = 42;
};
template <class T> struct C {
  T *p;
  explicit C(T *v = new T) : p(v) {}
  ~C() { delete p; }
};
int main() { return C<X>{}.p->n; }
