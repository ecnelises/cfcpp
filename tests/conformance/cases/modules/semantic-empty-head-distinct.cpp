/* cf-test
purpose = "Use the default of the concept parameter when the argument concept has a different one."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_distinct.cppm"]
mode = "run"
result = 42
*/
import semantic_empty_head_distinct;
int main() { return test<Check>(); }
