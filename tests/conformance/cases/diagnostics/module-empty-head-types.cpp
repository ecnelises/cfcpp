/* cf-test
purpose = "An empty type pack cannot satisfy a concept requiring one element."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_bad_types.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_empty_head_bad_types;
int main() {
  return test<Check>(); // cf-fail
}
