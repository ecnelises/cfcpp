/* cf-test
purpose = "A public alias can name a private nested type in the qualifier."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class B {
  struct A {
    template<class T> int f(T a) { return a.n; }
  };

public:
  using Visible = A;
};
class X {
  template<class T> friend int B::Visible::f(T);
  int n = 42;
};
int main() { return B::Visible{}.f(X{}); }
