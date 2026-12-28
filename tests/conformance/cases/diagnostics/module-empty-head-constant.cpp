/* cf-test
purpose = "A constraint on a defaulted constant can reject the imported candidate."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_bad_constant.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_empty_head_bad_constant;
int main() {
  return test<Check>(); // cf-fail
}
