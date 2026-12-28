/* cf-test
purpose = "Check the lengths of repeated list deductions."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_two_short.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_two_short;
int main() {
  return f(List<int, short>{}, List<int>{}); // cf-fail
}
