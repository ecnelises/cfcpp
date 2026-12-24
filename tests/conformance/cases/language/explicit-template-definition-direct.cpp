/* cf-test
purpose = "Preserve an explicit constructor template on an out-of-class definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> explicit C(T);
};
template <class U> C::C(U a) : n(a) {}
int main() { return C(42).n; }
