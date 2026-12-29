/* cf-test
purpose = "Choose the non-const overload on a mutable object."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct A {
  template<class V> int f(V v) const { return v.n; }
  template<class T> int f(T v) { return v.n; }
};
class X {
  template<class T> friend int A::f(T);
  int n = 42;
};
int main() { return A{}.f(X{}); }
