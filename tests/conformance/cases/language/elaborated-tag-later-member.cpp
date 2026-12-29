/* cf-test
purpose = "A later nested definition does not change a previously bound field type."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  struct S *p;
  struct S {
    int n;
  };
};
struct S {
  int n;
};
int main() {
  S s{42};
  A a{&s};
  return a.p->n;
}
