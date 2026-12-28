/* cf-test
purpose = "Supply size queries to the value pack of a concept template parameter."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_sizes.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_sizes;
int main() { return eval<Accept, int, short>(); }
