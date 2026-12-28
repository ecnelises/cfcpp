/* cf-test
purpose = "Require a separate array bound to agree with the nested pack size."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_bound.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_bound;
int main() {
  int a[3] = {13, 29};
  return f(List<int, short>{}, a); // cf-fail
}
