/* cf-test
purpose = "A pointer argument must refer to the same list as a value argument."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_length.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_length;
int main() {
  return f(List<int, short>{}, (List<short, int> *)nullptr); // cf-fail
}
