/* cf-test
purpose = "Reject auto initialized by an uncalled bound member."
clauses = ["dcl.spec.auto", "expr.ref"]
mode = "diagnose"
code = "E.sema"
*/
struct Base {};
struct A : Base {
  int f(int x) { return x + 1; }
};
int seen;
A global;
A &get() {
  ++seen;
  return global;
}

int main() {
  auto cb = get().f; // cf-fail
  return 42;
}
