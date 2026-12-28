/* cf-test
purpose = "An empty expansion of value arguments leaves only the compound requirement type."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_result_no_values.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_result_no_values;
int main() { return test<>(); }
