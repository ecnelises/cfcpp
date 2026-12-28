/* cf-test
purpose = "Require a class specialization to deduce a template and a type pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_typehead.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_typehead;
int main() {
  return f(42); // cf-fail
}
