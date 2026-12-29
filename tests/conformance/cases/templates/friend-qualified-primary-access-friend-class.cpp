/* cf-test
purpose = "A friend of the owner can name its private class."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X;
class A {
  friend class X;
  struct R {
    template<class T> int f(T a) { return a.n; }
  };

public:
  int test();
};
class X {
  template<class T> friend int A::R::f(T);
  int n = 42;
};
int A::test() { return R{}.f(X{}); }
int main() { return A{}.test(); }
