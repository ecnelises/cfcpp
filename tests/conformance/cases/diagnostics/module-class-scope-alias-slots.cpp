/* cf-test
purpose = "A specialization written with argument aliases must preserve each formal slot."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_slots.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_alias_slots;
int main() {
  using R = X<int, int>;

  return R{}.f(); // cf-fail
}
