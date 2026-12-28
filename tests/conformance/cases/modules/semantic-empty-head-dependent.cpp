/* cf-test
purpose = "Evaluate a concept parameter's second default using the first defaulted type."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_dependent.cppm"]
mode = "run"
result = 42
*/
import semantic_empty_head_dependent;
int main() { return test<Check>(); }
