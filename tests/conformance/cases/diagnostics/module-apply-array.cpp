/* cf-test
purpose = "Include the array extent when checking a size fold."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_bad_array.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_apply_bad_array;
int main() {
  return test<char, short>(); // cf-fail
}
