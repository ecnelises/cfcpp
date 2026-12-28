/* cf-test
purpose = "A cast on a namespace object must not turn it into a parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_parameter_cast.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_parameter_cast;
int main() {
  return X<4>{}.f(); // cf-fail
}
