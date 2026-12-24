/* cf-test
purpose = "Preserve constexpr and explicit conditions on a constructor definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  int n;
  template <class T> constexpr explicit(sizeof(T) == 1) C(T x);
};
template <class U> constexpr C::C(U a) : n(a) {}
constexpr C c = 21;
int main() { return c.n + C(char(21)).n; }
