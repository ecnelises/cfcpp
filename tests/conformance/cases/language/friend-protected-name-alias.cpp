/* cf-test
purpose = "Declare an alias in the befriended class."
clauses = ["class.access.base", "dcl.typedef"]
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
struct F {
  using J = B::I;
  static J f() { return 42; }
};
int main() { return F::f(); }
