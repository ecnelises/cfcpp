/* cf-test
purpose = "A member pointer declaration does not declare a nested class."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct A {
  struct S *p;
};
A::S *q; // cf-fail
int main() { return 42; }
