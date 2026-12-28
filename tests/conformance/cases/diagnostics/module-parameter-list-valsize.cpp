/* cf-test
purpose = "Reject a shorter repeat of an integer sequence."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_valsize.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_valsize;
int main() {
  return f(Seq<13, 29>{}, Seq<13>{}); // cf-fail
}
