/* cf-test
purpose = "Unequal constant values stay distinct across global qualification."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_global_different.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_global_different;
int main() {
  return X<4>{}.f(); // cf-fail
}
