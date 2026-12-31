/* cf-test
purpose = "Reject equally good surrogates inherited along different base paths."
clauses = ["module.unit", "module.import", "over.call.object"]
mode = "diagnose"
units = ["units/semantic_part_dual_surrogate_0.cppm","units/semantic_part_dual_surrogate.cppm"]
code = "E.overload.ambiguous"
*/
import semantic_part_dual_surrogate;

int main() {
  D d;
  return d(40); // cf-fail
}
