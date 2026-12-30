/* cf-test
purpose = "Enforce access through an object expression."
clauses = ["class.access", "expr.ref"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
int main() { return A{}.v; } // cf-fail
