/* cf-test
purpose = "Ignore an overload with a different parameter in a sibling inline namespace."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace L {
inline namespace I {
template<class T> int f(T v) { return v.n; }
} // namespace I
inline namespace J {
template<class T> int f(T *);
}
} // namespace L
class X {
  template<class T> friend int L::f(T);
  int n = 42;
};
int main() { return L::f(X{}); }
