/* cf-test
purpose = "Match all leading class arguments before deducing a trailing list."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_prefix.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_prefix;
int main() {
  return X<int, short>{}.f(List<int, char, int, short>{}); // cf-fail
}
