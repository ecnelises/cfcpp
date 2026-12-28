/* cf-test
purpose = "A bound global object must stay distinct from a same-named template parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_parameter.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_parameter;
int main() {
  return X<4>{}.f(); // cf-fail
}
