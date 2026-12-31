/* cf-test
purpose = "Exclude an explicit inherited conversion from surrogate call candidates."
clauses = ["module.unit", "module.import", "over.call.object"]
mode = "diagnose"
units = ["units/semantic_part_explicit_surrogate_0.cppm","units/semantic_part_explicit_surrogate.cppm"]
code = "E.lookup.member"
*/
import semantic_part_explicit_surrogate;

int main() {
  D d;
  return d(40); // cf-fail
}
