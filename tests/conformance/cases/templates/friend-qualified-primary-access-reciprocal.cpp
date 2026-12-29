/* cf-test
purpose = "Accept a private member template when the grantor already has access."
clauses = ["class.friend", "class.access"]
mode = "run"
result = 42
*/
class X;
class A {
  friend class X;
  template<class T> int f(T v) { return v.n; }

public:
  int test();
};
class X {
  template<class T> friend int A::f(T);
  int n = 42;
};
int A::test() { return f(X{}); }
int main() { return A{}.test(); }
