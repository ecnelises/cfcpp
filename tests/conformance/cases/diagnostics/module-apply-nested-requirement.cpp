/* cf-test
purpose = "Failure of a nested concept application makes the requirement false."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_nested_requirement.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_nested_requirement;
int main() {
  return test<int>(); // cf-fail
}
