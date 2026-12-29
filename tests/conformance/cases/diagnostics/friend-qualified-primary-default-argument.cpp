/* cf-test
purpose = "A qualified friend cannot introduce a function parameter default."
clauses = ["temp.friend", "dcl.fct.default"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U = {}); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
