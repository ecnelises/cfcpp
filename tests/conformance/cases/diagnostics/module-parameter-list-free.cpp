/* cf-test
purpose = "Reject a scalar in place of a single list parameter."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_free.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_free;
int main() {
  return f(1); // cf-fail
}
