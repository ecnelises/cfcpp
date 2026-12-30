/* cf-test
purpose = "Reject a reference placeholder for an unresolved overload set."
clauses = ["dcl.spec.auto", "over.over"]
mode = "diagnose"
code = "E.sema"
*/
struct A {
  static int f(int x) { return x + 1; }
  static void f();
};
int seen;
A global;
A &get() {
  ++seen;
  return global;
}

int main() {
  auto &cb = get().f; // cf-fail
  return 42;
}
