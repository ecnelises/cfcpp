/* cf-test
purpose = "Admit an inherited constructor with explicit false in a function call."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit(false) C(T a) : n(a) {}
};
struct D : C {
  using C::C;
};
int f(D d) { return d.n; }
int main() { return f(42); }
