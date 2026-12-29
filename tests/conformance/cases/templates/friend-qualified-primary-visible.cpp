/* cf-test
purpose = "Nominate a previously hidden primary after a namespace definition."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace L {
struct A {
  template<class U> friend int f(U);
};
template<class T> int f(T x) { return x.n; }
class B {
  int n = 42;
  template<class V> friend int L::f(V);
};
} // namespace L
int main() { return L::f(L::B{}); }
