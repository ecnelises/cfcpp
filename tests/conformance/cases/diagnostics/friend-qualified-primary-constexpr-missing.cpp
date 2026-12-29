/* cf-test
purpose = "Reject a missing constexpr specifier on the friend."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace L {
template<class T> constexpr int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
