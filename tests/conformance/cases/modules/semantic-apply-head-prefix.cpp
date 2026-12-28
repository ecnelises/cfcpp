/* cf-test
purpose = "Supply a fixed argument and then populate the pack of a concept template parameter."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_prefix.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_prefix;
int main() { return eval<Accept, int, short>(); }
