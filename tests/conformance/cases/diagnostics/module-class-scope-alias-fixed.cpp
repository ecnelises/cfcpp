/* cf-test
purpose = "An imported alias for a parameter is distinct from int even at an int call site."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_fixed.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_alias_fixed;
int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
