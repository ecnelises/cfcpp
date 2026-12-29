/* cf-test
purpose = "Different type slots cannot share an atomic constraint just because substitution makes their types equal."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_position.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_alias_position;
int main() {
  using Y = X<int, int>;
  return Y{}.f(); // cf-fail
}
