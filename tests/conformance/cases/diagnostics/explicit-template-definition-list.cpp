/* cf-test
purpose = "Reject an explicit constructor selected by copy-list-initialization."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct C {
  int n;
  template <class T> explicit(sizeof(T) == 1) C(T x);
};
template <class U> C::C(U a) : n(a) {}
int main() {
  C c = {char(42)}; // cf-fail
  return c.n;
}
