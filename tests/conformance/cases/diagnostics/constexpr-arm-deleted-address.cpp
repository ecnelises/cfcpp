/* cf-test
purpose = "Reject a discarded address of a deleted function."
clauses = ["basic.def.odr", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
int f(int) = delete;
int main() {
  if constexpr (false)
    auto p = f; // cf-fail
  return 42;
}
