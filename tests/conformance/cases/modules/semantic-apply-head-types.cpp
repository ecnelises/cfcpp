/* cf-test
purpose = "Pass a full type pack to an imported concept template parameter."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_types.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_types;
int main() { return eval<Accept, int, short>(); }
