/* cf-test
purpose = "Follow a class alias chain without coalescing different parameter positions."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_alias_chain_slots.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_class_scope_alias_chain_slots;
int main() {
  using R = X<int, int>;

  return R{}.f(); // cf-fail
}
