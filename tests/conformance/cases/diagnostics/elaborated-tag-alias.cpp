/* cf-test
purpose = "Reject the name of an alias for an unrelated class."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
struct X {};
using S = X;
struct A {
  struct S *p; // cf-fail
};
int main() { return 42; }
