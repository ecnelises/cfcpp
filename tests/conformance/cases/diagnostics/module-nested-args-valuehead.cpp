/* cf-test
purpose = "Require a class specialization to deduce a template and a value pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_valuehead.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_valuehead;
int main() {
  return f(42); // cf-fail
}
