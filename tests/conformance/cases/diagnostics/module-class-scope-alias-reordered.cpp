/* cf-test
purpose = "A permutation of template arguments does not designate the current instantiation for normalization."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_reordered.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_alias_reordered;
int main() {
  using Y = X<int, int>;
  return Y{}.f(); // cf-fail
}
