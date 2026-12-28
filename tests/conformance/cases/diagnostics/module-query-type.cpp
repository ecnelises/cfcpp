/* cf-test
purpose = "Mapping to a different type than an omitted default yields distinct atomic constraints."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_bad_type.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_query_bad_type;
int main() {
  return choose(0); // cf-fail
}
