/* cf-test
purpose = "Require the inner list even when the outer class template matches."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_nested.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_nested;
int main() {
  return f(List<int, short>{}); // cf-fail
}
