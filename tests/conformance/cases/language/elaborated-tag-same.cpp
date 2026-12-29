/* cf-test
purpose = "A redundant alias for an existing class preserves its tag."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
using S = S;
struct A {
  struct S *p;
};
int main() {
  S s{42};
  A a{&s};
  return a.p->n;
}
