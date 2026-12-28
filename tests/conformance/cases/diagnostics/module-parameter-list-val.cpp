/* cf-test
purpose = "Compare values at corresponding positions of two integer sequences."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_val.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_val;
int main() {
  return f(Seq<13, 29>{}, Seq<13, 30>{}); // cf-fail
}
