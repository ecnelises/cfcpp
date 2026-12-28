/* cf-test
purpose = "Do not conflate a scalar type query with a different integer value."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_bad_scalar.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_query_bad_scalar;
int main() {
  return choose(0); // cf-fail
}
