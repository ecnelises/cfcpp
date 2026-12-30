/* cf-test
purpose = "Reject a private return type in an unrelated function."
clauses = ["dcl.type.elab", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
enum A::E f() { return A::v; } // cf-fail
int main() { return 42; }
