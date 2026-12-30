/* cf-test
purpose = "Check access through the declaring enum type."
clauses = ["class.access", "dcl.enum"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
int main() { return A::E::v; } // cf-fail
