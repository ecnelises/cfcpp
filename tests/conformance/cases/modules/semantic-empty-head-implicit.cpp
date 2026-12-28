/* cf-test
purpose = "Use a default from the imported concept parameter even if the supplied concept has none."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_implicit.cppm"]
mode = "run"
result = 42
*/
import semantic_empty_head_implicit;
int main() { return test<Check>(); }
