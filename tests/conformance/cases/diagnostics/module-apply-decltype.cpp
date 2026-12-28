/* cf-test
purpose = "Keep the cast type in each expanded decltype argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_decltype.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_decltype;
int main() {
  return test<short, short>(); // cf-fail
}
