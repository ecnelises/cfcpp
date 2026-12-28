/* cf-test
purpose = "Keep a namespace object and a constant parameter separate in arithmetic."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_parameter_sum.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_parameter_sum;
int main() {
  return X<4>{}.f(); // cf-fail
}
