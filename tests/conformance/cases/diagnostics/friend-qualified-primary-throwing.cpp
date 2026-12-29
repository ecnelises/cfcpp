/* cf-test
purpose = "Reject a friend missing a required nonthrowing specification."
clauses = ["temp.friend", "except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
namespace L {
template<class T> int f(T x) noexcept { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
