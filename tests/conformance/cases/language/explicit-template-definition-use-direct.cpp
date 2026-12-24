/* cf-test
purpose = "Use a direct constructor specialization before its definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit(sizeof(T) == 1) C(T);
};
int before() { return C(char(21)).n; }
template <class U> C::C(U a) : n(a) {}
int main() {
  C c = 21;
  return c.n + before();
}
