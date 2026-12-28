/* cf-test
purpose = "Reject a shorter call argument pack than the nested list."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_same_len.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_same_len;
int main() {
  return f(List<int, short>{}, 1); // cf-fail
}
