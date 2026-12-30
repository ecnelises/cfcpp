/* cf-test
purpose = "Keep private static functions inaccessible."
clauses = ["class.access.base", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct F;
struct A {
private:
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
  static int f() { return B::get(); } // cf-fail
};
int main() { return F::f(); }
