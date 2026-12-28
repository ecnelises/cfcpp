/* cf-test
purpose = "Compute the value pack of a dependent concept-id by expanding a multiplication."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_arithmetic.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_arithmetic;
int main() { return eval<Accept, 1, 2>(); }
