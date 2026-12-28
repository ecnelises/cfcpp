/* cf-test
purpose = "Reject a different mapped size after removing the original interface."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_bad_other.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_mapped_bad_other;
int main() {
  return choose(0); // cf-fail
}
