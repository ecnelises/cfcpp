/* cf-test
purpose = "Apply the concept parameter's own default constant before checking the constraint."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_constant.cppm"]
mode = "run"
result = 42
*/
import semantic_empty_head_constant;
int main() { return test<Check>(); }
