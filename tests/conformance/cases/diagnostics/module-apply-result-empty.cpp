/* cf-test
purpose = "A nonempty explicit list fails a return type constraint requiring no extra arguments."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_result_empty.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_result_empty;
int main() {
  return test<short>(); // cf-fail
}
