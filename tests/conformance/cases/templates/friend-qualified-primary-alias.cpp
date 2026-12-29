/* cf-test
purpose = "Follow the namespace identity behind a namespace alias."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
namespace A = L;
class X {
  template<class U> friend int A::f(U);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
