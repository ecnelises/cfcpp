/* cf-test
purpose = "Enforce private base access for a derived class's friend."
clauses = ["class.access", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
struct B : A {
  friend struct F;
};
struct F {
  static int f() { return B::v; } // cf-fail
};
int main() { return F::f(); }
