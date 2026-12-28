/* cf-test
purpose = "A dependent concept-id can bind an empty type pack."
clauses = ["module.import", "temp.param", "temp.arg.template", "temp.constr.concept"]
years = [26]
units = ["units/semantic_empty_head_types.cppm"]
mode = "run"
result = 42
*/
import semantic_empty_head_types;
int main() { return test<Check>(); }
