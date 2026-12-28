/* cf-test
purpose = "An importer cannot use the eventual argument to fold a symbolic query."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_bad_dependent.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_mapped_bad_dependent;
int main() {
  return choose(0); // cf-fail
}
