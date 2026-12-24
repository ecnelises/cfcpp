/* cf-test
purpose = "Carry a default argument and explicit condition into a definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit(sizeof(T) == 1) C(T x, int i = sizeof(T));
};
template <class U> C::C(U a, int i) : n(a + i) {}
int main() {
  C c = 38;
  return c.n;
}
