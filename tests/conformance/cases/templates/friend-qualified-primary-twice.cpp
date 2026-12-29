/* cf-test
purpose = "Permit a repeated friend declaration with renamed parameters."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U);
  template<class W> friend int L::f(W);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
