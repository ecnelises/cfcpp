/* cf-test
purpose = "Do not complete an ordinary class as a union."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
struct A {
  struct S *p;
};
union S { // cf-fail
  int n;
};
int main() { return 42; }
