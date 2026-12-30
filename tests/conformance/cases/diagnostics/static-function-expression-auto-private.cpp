/* cf-test
purpose = "Check access even when a placeholder would decay the function."
clauses = ["dcl.spec.auto", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {};
struct A : Base {
private:
  static int f(int x) { return x + 1; }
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
