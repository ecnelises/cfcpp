/* cf-test
purpose = "Swapping an imported symbolic and fixed type mapping does not establish ordering."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_bad_position.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_mapped_bad_position;
int main() {
  return choose(0); // cf-fail
}
