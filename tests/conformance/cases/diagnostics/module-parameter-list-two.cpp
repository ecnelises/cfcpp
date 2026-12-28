/* cf-test
purpose = "Reject reversed type arguments in the second list."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_two.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_two;
int main() {
  return f(List<int, short>{}, List<short, int>{}); // cf-fail
}
