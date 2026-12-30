/* cf-test
purpose = "Reject inaccessible names in an elaborated type specifier."
clauses = ["class.access", "dcl.type.elab"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  struct T {
    int i = 42;
  };
};
int main() {
  struct A::T t; // cf-fail
  return t.i;
}
