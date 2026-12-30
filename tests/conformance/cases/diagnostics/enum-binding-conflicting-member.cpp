/* cf-test
purpose = "Diagnose conflict with an existing static member in the target scope."
clauses = ["dcl.enum", "basic.scope.class"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct A {
  enum E : int;
  static int v;
};
enum A::E : int { v = 42 }; // cf-fail
int main() { return A::v; }
