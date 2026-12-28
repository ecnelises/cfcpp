/* cf-test
purpose = "Qualifying the first operand must preserve the distinction from the member."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr"]
units = ["units/semantic_static_mapping_hidden_first.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_static_mapping_hidden_first;
int main() {
  return X<4>{}.f(); // cf-fail
}
