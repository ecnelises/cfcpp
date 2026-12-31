/* cf-test
purpose = "Reject an inaccessible inherited conversion selected for an object call."
clauses = ["module.unit", "module.import", "over.call.object"]
mode = "diagnose"
units = ["units/semantic_part_private_surrogate_0.cppm","units/semantic_part_private_surrogate.cppm"]
code = "E.member.access"
*/
import semantic_part_private_surrogate;

int main() {
  D d;
  return d(40); // cf-fail
}
