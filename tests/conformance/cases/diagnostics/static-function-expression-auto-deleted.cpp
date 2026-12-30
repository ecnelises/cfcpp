/* cf-test
purpose = "Reject a deleted static function before placeholder deduction."
clauses = ["dcl.spec.auto", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Base {};
struct A : Base {
  static int f(int x) = delete;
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
