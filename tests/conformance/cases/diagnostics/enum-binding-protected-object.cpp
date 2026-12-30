/* cf-test
purpose = "Enforce protected access through an object."
clauses = ["class.access", "expr.ref"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
protected:
  enum E { v = 42 };
};
int main() { return A{}.v; } // cf-fail
