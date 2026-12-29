/* cf-test
purpose = "A pointer overload does not inherit friendship from the by-value primary."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace L {
template<class T> int f(T x) { return 1; }
template<class T> int f(T *x) { return x->n; } // cf-fail
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U);
  int n = 42;
};
} // namespace B
int main() {
  B::X x;
  return L::f(&x);
}
