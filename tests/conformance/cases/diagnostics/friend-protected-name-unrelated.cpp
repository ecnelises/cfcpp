/* cf-test
purpose = "Enforce access for a class without a friend declaration."
clauses = ["class.access.base", "class.friend"]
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
struct B : A {};
struct F {
  static int f() { return B::I(42); } // cf-fail
};
int main() { return F::f(); }
