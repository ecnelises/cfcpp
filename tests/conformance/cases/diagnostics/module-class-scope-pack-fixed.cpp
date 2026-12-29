/* cf-test
purpose = "An empty trailing pack does not turn an earlier parameter into a fixed type."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_pack_fixed.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_pack_fixed;
int main() {
  using R = X<int>;

  return R{}.f(); // cf-fail
}
