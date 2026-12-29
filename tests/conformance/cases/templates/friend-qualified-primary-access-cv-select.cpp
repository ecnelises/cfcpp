/* cf-test
purpose = "Access is checked on the selected mutable member."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class A {
  template<class T> int f(T v) const { return 0; }

public:
  template<class T> int f(T v) { return v.n; }
};
class X {
  template<class T> friend int A::f(T);
  int n = 42;
};
int main() { return A{}.f(X{}); }
