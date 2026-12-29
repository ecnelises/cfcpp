/* cf-test
purpose = "Keep a distinct unqualified friend alongside a qualified declaration."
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
  template<class W> friend int f(W);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
