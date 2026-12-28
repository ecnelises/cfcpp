/* cf-test
purpose = "Reject an incorrect leading type before a list expansion."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_middle.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_middle;
int main() {
  return f(List<char, int, short>{}); // cf-fail
}
