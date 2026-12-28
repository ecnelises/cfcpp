/* cf-test
purpose = "Supply a dependent return type constraint with expanded constant arguments."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_result_sizes.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_result_sizes;
int main() { return eval<Accept, int, short>(); }
