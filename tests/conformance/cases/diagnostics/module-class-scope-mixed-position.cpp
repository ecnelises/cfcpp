/* cf-test
purpose = "Retain parameter positions before the integer argument in a mixed template-id."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_mixed_position.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_mixed_position;
int main() {
  using R = X<int, int, 4>;

  return R{}.f(); // cf-fail
}
