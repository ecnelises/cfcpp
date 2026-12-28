/* cf-test
purpose = "The second default must use the preceding type from the imported head."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_bad_dependent.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_empty_head_bad_dependent;
int main() {
  return test<Check>(); // cf-fail
}
