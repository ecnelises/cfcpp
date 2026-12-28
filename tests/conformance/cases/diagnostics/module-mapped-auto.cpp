/* cf-test
purpose = "Preserve the type deduced from a mapped sizeof when ordering against an int argument."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_bad_auto.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_mapped_bad_auto;
int main() {
  return choose(0); // cf-fail
}
