/* cf-test
purpose = "Each iteration of the fold can also pass all constants to the same concept."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_value_fold.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_value_fold;
int main() { return test<1, 2>(); }
