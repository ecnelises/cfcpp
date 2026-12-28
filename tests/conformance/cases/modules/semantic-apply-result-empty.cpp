/* cf-test
purpose = "Expanding no arguments in a compound requirement preserves its implicit argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_result_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_result_empty;
int main() { return test<>(); }
