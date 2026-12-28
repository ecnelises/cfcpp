/* cf-test
purpose = "An explicit argument must agree with the list even when a default is available."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_default.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_default;
int main() {
  return f(List<int, short>{}, List<int, int>{}); // cf-fail
}
