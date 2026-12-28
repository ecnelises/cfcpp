/* cf-test
purpose = "A pointer cannot be formed from a reference pack element."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_pointer.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_pointer;
int main() {
  return test<int, int &>(); // cf-fail
}
