/* cf-test
purpose = "Rebind names in a dependent explicit constructor condition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit(sizeof(T) == 1) C(T x);
};
template <class U> C::C(U a) : n(a) {}
int fun(C c) { return c.n; }
int main() { return C(char(21)).n + fun(21); }
