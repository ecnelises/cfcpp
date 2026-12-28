/* cf-test
purpose = "A defaulted member parameter cannot reorder the enclosing class pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_fixedclass.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_fixedclass;
int main() {
  return X<int, short>{}.f(List<short, int>{}); // cf-fail
}
