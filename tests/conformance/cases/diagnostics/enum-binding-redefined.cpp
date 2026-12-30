/* cf-test
purpose = "Reject a second definition of a class enum."
clauses = ["dcl.enum", "basic.def.odr"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct A {
  enum E { v };
};
enum A::E { w }; // cf-fail
int main() { return 42; }
