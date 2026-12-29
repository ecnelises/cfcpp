/* cf-test
purpose = "Retain both const and volatile on the implicit object."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct A {
  template<class T> int f(T v) const volatile { return v.n; }
};
class X {
  template<class T> friend int A::f(T) const volatile;
  int n = 42;
};
int main() { return A{}.f(X{}); }
