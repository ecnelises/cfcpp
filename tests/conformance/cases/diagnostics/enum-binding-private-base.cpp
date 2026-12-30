/* cf-test
purpose = "Check the base access path of an inherited enumeration type."
clauses = ["dcl.type.elab", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  enum E { v };
};
class D : A {};
enum D::E e; // cf-fail
int main() { return 42; }
