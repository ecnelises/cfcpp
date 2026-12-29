/* cf-test
purpose = "A qualified definition needs an actual nested class declaration."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct A {
  struct S *p;
};
struct A::S { // cf-fail
  int n;
};
int main() { return 42; }
