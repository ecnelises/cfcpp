/* cf-test
purpose = "A later definition matches a parameter that introduced the class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
int f(struct S *x);
struct S {
  int n;
};
int f(S *p) { return p->n; }
int main() {
  S s{42};
  return f(&s);
}
