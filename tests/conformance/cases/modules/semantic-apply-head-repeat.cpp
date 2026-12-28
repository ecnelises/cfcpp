/* cf-test
purpose = "Independent expansions fill the same concept parameter pack in sequence."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_repeat.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_repeat;
int main() { return eval<Accept, int, short>(); }
