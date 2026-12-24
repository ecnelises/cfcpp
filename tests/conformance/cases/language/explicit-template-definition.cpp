/* cf-test
purpose = "Retain explicit false on an out-of-class definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit(false) C(T x);
};
template <class U> C::C(U a) : n(a) {}
int fun(C c) { return c.n; }
int main() { return fun(42); }
