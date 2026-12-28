/* cf-test
purpose = "Reject a truncated list when expanding only the class pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_outer.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_outer;
int main() {
  return X<int, short>{}.f(List<int>{}, 1, short()); // cf-fail
}
