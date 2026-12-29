/* cf-test
purpose = "Grant two distinct primaries with the same terminal name access."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T a) { return a.n; }
} // namespace L
namespace M {
template<class T> int f(T a) { return a.k; }
} // namespace M
class X {
  int n = 22, k = 20;
  template<class T> friend int L::f(T);
  template<class T> friend int M::f(T);
};
int main() { return L::f(X{}) + M::f(X{}); }
