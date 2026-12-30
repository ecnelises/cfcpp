/* cf-test
purpose = "Reject an inaccessible enumerator qualified by its declaring base."
clauses = ["class.access", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
struct B : A {
  static int f() { return A::v; } // cf-fail
};
int main() { return B::f(); }
