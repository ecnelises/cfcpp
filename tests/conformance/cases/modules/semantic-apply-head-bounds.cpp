/* cf-test
purpose = "Compute an array bound for each element of a dependent concept-id."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_bounds.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_bounds;
int main() { return eval<Accept, int, short>(); }
