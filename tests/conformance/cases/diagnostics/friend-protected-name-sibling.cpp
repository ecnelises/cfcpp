/* cf-test
purpose = "Reject a protected field access through a sibling."
clauses = ["class.access.base", "class.protected"]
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
struct C : A {};
struct F {
  static int f() { return C{}.field; } // cf-fail
};
int main() { return F::f(); }
