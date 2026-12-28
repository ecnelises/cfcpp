/* cf-test
purpose = "An empty list conflicts with a nonempty deduction."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_empty.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_empty;
int main() {
  return f(List<int, short>{}, List<>{}); // cf-fail
}
