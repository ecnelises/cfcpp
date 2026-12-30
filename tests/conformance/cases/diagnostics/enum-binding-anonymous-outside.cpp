/* cf-test
purpose = "Keep enumerators of private unnamed enums private."
clauses = ["class.access", "dcl.enum"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  enum { v = 42 };
};
int main() { return A::v; } // cf-fail
