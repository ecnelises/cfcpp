/* cf-test
purpose = "Keep unequal alignment operands distinct in imported mappings."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_bad_alignment.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_query_bad_alignment;
int main() {
  return choose(0); // cf-fail
}
