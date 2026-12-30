/* cf-test
purpose = "Reject direct use of a private enumeration type."
clauses = ["dcl.type.elab", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  enum E { v };
};
enum A::E e; // cf-fail
int main() { return 42; }
