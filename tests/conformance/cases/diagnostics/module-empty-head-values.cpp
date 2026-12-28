/* cf-test
purpose = "The imported dependent concept receives a pack of length zero."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_bad_values.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_empty_head_bad_values;
int main() {
  return test<Check>(); // cf-fail
}
