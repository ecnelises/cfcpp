/* cf-test
purpose = "Use an explicit inherited constructor in direct initialization."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit C(T a) : n(a) {}
};
struct D : C {
  using C::C;
};
int main() { return D(42).n; }
