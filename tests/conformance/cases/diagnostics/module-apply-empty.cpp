/* cf-test
purpose = "An empty pack fails a constraint on its cardinality."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_empty.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_empty;
int main() {
  return test<>(); // cf-fail
}
