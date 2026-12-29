/* cf-test
purpose = "Do not complete a union as a struct."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
class A {
  union S *p;
};
struct S { // cf-fail
  int n;
};
int main() { return 42; }
