/* cf-test
purpose = "Use an implicit constructor before its out-of-class definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  template <class T> explicit(false) C(T);
  int n;
};
int before() {
  C c = 21;
  return c.n;
}
template <class U> C::C(U a) : n(a) {}
int main() { return before() + C(21).n; }
