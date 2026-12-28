/* cf-test
purpose = "A qualified namespace constant cannot select a class constant."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_namespace_member.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_namespace_member;
int main() {
  return X<4>{}.f(); // cf-fail
}
