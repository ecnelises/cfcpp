/* cf-test
purpose = "Require all nested arguments to be const lvalue references."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_ref.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_ref;
int main() {
  return f(List<const int &, short &>{}); // cf-fail
}
