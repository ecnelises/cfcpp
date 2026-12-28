/* cf-test
purpose = "Arithmetic does not turn a member into a namespace object."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_hidden_sum.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_hidden_sum;
int main() {
  return X<4>{}.f(); // cf-fail
}
