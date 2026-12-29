/* cf-test
purpose = "A field and a later namespace definition refer to the same class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  struct S *p;
};
struct S {
  int n;
};
int main() {
  S s{42};
  A a{&s};
  return a.p->n;
}
