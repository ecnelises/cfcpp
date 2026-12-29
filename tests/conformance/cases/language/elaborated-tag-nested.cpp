/* cf-test
purpose = "Skip multiple levels of enclosing classes."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  struct B {
    struct S *q;
  };
};
struct S {
  int n;
};
int main() {
  S s{42};
  A::B x{&s};
  return x.q->n;
}
