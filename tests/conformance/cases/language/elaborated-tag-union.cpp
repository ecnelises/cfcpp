/* cf-test
purpose = "Complete a union introduced by a member pointer."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  union S *p;
};
union S {
  int n;
};
int main() {
  S s{42};
  A a{&s};
  return a.p->n;
}
