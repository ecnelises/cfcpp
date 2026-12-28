/* cf-test
purpose = "A member initialized from a global object remains distinct from a dependent member."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_global_member.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_global_member;
int main() {
  return X<4>{}.f(); // cf-fail
}
