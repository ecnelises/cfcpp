/* cf-test
purpose = "One element cannot satisfy a concept requiring two."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_types.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_types;
int main() {
  return test<int>(); // cf-fail
}
