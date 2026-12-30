/* cf-test
purpose = "Reject a selected deleted default constructor."
clauses = ["stmt.if", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct A {
  A() = delete;
};
int main() {
  if constexpr (false) {
    A x; // cf-fail
  }
  return 42;
}
