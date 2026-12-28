/* cf-test
purpose = "The value computed in an imported alias differs from the explicit class argument."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_bad_alias.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_mapped_bad_alias;
int main() {
  return choose(0); // cf-fail
}
