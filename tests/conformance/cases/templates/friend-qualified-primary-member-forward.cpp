/* cf-test
purpose = "Preserve a grant through an out-of-class member definition."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct A {
  template<class T> int f(T v);
};
class X {
  int n = 42;
  template<class T> friend int A::f(T);
};
template<class V> int A::f(V v) { return v.n; }
int main() { return A{}.f(X{}); }
