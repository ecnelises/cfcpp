/* cf-test
purpose = "The default on the argument concept does not replace the one visible in the imported head."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_bad_distinct.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_empty_head_bad_distinct;
int main() {
  return test<Check>(); // cf-fail
}
