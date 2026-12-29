/* cf-test
purpose = "Declare a class on the right of an alias declaration."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  using P = class S *;
};
struct S {
  int n;
};
int main() {
  S s{42};
  A::P p = &s;
  return p->n;
}
