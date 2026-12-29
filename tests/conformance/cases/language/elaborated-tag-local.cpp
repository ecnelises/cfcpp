/* cf-test
purpose = "Complete the tag of a local member in its enclosing block."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
int main() {
  struct A {
    struct S *p;
  };
  struct S {
    int n;
  };
  S s{42};
  A a{&s};
  return a.p->n;
}
