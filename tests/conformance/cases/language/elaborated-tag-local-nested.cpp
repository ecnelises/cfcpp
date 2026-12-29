/* cf-test
purpose = "Cross both local classes on the way to the block."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
int main() {
  struct A {
    struct B {
      struct S *p;
    };
  };
  struct S {
    int n;
  };
  S s{42};
  A::B b{&s};
  return b.p->n;
}
