/* cf-test
purpose = "Every element of the expanded list must be a class specialization."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_group.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_group;
int main() {
  return f(List<List<int>, short>{}); // cf-fail
}
