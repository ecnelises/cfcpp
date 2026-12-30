/* cf-test
purpose = "Enforce an inaccessible path above the granting class."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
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
struct C : private B {};
struct F {
  static int f() { return C::I(42); } // cf-fail
};
int main() { return F::f(); }
