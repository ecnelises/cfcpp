/* cf-test
purpose = "Retain existing template and function defaults after a friend declaration."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T, class V = int> int f(T x, V v = 2) { return x.n + v; }
} // namespace L
class X {
  template<class T, class U> friend int L::f(T, U);
  int n = 40;
};
int main() { return L::f(X{}); }
