/* cf-test
purpose = "Check each grouped shift result before accepting the specialization."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_shift.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_shift;
int main() {
  return f<int, short>(List<int, short>{}, Seq<1, 1>{}); // cf-fail
}
