/* cf-test
purpose = "Reject unqualified use of a private enumerator by a derived member."
clauses = ["class.access", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
struct B : A {
  static int f() { return v; } // cf-fail
};
int main() { return B::f(); }
