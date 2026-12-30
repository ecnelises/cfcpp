/* cf-test
purpose = "Name the protected type through a further public derived class."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct F;
struct A {
protected:
  using I = int;
  struct X {
    int i;
  };
  static inline int n = 42;
  static int get() { return 42; }
  enum { V = 42 };
  int field = 42;
};
struct B : A {
  friend struct F;
};
struct C : B {};
struct F {
  static int f() { return C::I(42); }
};
int main() { return F::f(); }
