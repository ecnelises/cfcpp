/* cf-test
purpose = "Check trailing constraints in a direct construction requirement."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.constr.atomic"]
mode = "run"
result = 42
*/
struct X {
  template <class T>
  explicit X(T t)
    requires requires { t + t; }
  {}
};
template <class T>
concept Test = requires(T x) { static_cast<X>(x); };
static_assert(Test<int>);
int main() { return 42; }
