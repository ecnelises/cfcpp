/* cf-test
purpose = "Require the fixed first value in a sequence."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_valprefix.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_valprefix;
int main() {
  return f(Seq<1, 13, 29>{}); // cf-fail
}
