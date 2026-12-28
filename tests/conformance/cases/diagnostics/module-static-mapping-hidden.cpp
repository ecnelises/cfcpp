/* cf-test
purpose = "A dependent member and a same-named namespace constant have distinct mappings."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_hidden.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_hidden;
int main() {
  return X<4>{}.f(); // cf-fail
}
