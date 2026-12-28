/* cf-test
purpose = "An auto argument deduced from sizeof has a different type from the matching int literal."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_bad_deduced.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_query_bad_deduced;
int main() {
  return choose(0); // cf-fail
}
