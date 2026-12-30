/* cf-test
purpose = "Enforce an inaccessible path below the granting class."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct F;
struct A;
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
struct M : private A {};
struct B : M {
  friend struct F;
};
struct F {
  static int f() { return B::I(42); } // cf-fail
};
int main() { return F::f(); }
