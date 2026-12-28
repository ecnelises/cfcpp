/* cf-test
purpose = "Preserve the type order between nested and call argument expansions."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_same.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_same;
int main() {
  return f(List<int, short>{}, short(), 1); // cf-fail
}
