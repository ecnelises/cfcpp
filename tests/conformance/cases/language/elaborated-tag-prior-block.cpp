/* cf-test
purpose = "Reuse a class already defined in the same block."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
int main() {
  struct S {
    int n;
  };
  struct A {
    struct S *p;
  };
  S s{42};
  A a{&s};
  return a.p->n;
}
