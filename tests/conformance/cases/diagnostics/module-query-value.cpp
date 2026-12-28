/* cf-test
purpose = "An omitted value and a different explicit value have distinct mappings."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_bad_value.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_query_bad_value;
int main() {
  return choose(0); // cf-fail
}
