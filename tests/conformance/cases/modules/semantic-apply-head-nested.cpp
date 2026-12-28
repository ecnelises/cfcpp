/* cf-test
purpose = "Use a dependent concept-id with a type pack inside a nested requirement."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_nested;
int main() { return eval<Accept, int, short>(); }
