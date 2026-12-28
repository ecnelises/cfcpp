/* cf-test
purpose = "An inner pack cannot change the number of outer expansions."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_nested.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_nested;
int main() {
  return test<int, int, int>(); // cf-fail
}
