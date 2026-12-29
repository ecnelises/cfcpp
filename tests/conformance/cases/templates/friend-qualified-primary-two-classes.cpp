/* cf-test
purpose = "Grant a primary access to two unrelated classes."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
class X {
  template<class T> friend int L::f(T);
  int n = 42;
};
class Y {
  template<class T> friend int L::f(T);
  int n = 42;
};
int main() { return L::f(Y{}) + L::f(X{}) - 42; }
