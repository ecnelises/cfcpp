/* cf-test
purpose = "Reject use of struct with a visible union name."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
union S {
  int n;
};
struct A {
  struct S *p; // cf-fail
};
int main() { return 42; }
