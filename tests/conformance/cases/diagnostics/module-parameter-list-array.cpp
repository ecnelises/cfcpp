/* cf-test
purpose = "Check the bound of each expanded array pattern."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_array.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_array;
int main() {
  return f(List<int[2], short[3]>{}); // cf-fail
}
