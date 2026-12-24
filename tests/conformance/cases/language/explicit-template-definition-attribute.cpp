/* cf-test
purpose = "Match an attributed explicit constructor with its definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> [[nodiscard]] explicit(true) C(T);
};
template <class U> C::C(U a) : n(a) {}
int main() { return C(42).n; }
