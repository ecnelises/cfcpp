/* cf-test
purpose = "Reject a private unscoped enumerator accessed through the class."
clauses = ["class.access", "dcl.enum"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
int main() { return A::v; } // cf-fail
