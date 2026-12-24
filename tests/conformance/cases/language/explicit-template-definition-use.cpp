/* cf-test
purpose = "Use a specialization formed before its out-of-class definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit(sizeof(T) == 1) C(T x);
};
int before() {
  C a = 21;
  return a.n;
}
template <class U> C::C(U a) : n(a) {}
int main() {
  C c = 21;
  return before() + c.n;
}
