/* cf-test
purpose = "Reject a reference to void in an expanded concept argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_lvalue.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_lvalue;
int main() {
  return test<int, void>(); // cf-fail
}
