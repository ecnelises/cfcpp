/* cf-test
purpose = "Two copies of a singleton cannot satisfy a four element constraint."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_repeat.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_repeat;
int main() {
  return test<char>(); // cf-fail
}
