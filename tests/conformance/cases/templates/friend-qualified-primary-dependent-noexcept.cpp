/* cf-test
purpose = "Normalize parameter names in dependent exception conditions."
clauses = ["temp.friend", "except.spec"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) noexcept(sizeof(T) > 1) { return x.n; }
} // namespace L
class X {
  template<class V> friend int L::f(V) noexcept(sizeof(V) > 1);
  int n = 42;
};
int main() { return L::f(X{}); }
