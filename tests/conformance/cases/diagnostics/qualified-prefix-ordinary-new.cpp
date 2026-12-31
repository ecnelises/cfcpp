/* cf-test
purpose = "A new-type-id cannot use the template prefix on an ordinary class."
clauses = ["temp.names", "expr.new"]
mode = "diagnose"
code = "E.template"
*/
struct S {
  struct A {
    int x = 42;
  };
};
int main() {
  auto p = new S::template A; // cf-fail
  int v = p->x;
  delete p;
  return v;
}
