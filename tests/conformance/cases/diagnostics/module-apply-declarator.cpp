/* cf-test
purpose = "One pointer pattern cannot fill a pack of two."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_declarator.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_declarator;
int main() {
  return test<int>(); // cf-fail
}
