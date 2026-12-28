/* cf-test
purpose = "Reject a list whose deduced pack fails a trailing constraint."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_constraint.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_constraint;
int main() {
  return f(List<int>{}); // cf-fail
}
