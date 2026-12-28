/* cf-test
purpose = "Do not drop trailing type arguments in an expansion."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_tail.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_tail;
int main() {
  return test<int, int, int>(); // cf-fail
}
