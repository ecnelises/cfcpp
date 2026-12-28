/* cf-test
purpose = "Require the bound of an array of lists to match its parameter."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_arr.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_arr;
int main() {
  List<int, short> a[3];
  return f(a); // cf-fail
}
