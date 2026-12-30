/* cf-test
purpose = "Allow a friend to use a base private to the granting class."
clauses = ["class.access.base", "class.friend"]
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
struct B : private A {
  friend struct F;
};
struct F {
  static int f() { return B::I(42); }
};
int main() { return F::f(); }
