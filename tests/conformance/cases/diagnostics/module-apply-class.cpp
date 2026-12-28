/* cf-test
purpose = "Expansion of a singleton specialization supplies only one argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_class.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_class;
int main() {
  return test<int>(); // cf-fail
}
