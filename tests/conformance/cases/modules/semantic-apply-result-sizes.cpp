/* cf-test
purpose = "Pass a pack of sizes after the implicit return type constraint argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_result_sizes.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_result_sizes;
int main() { return test<int, short>(); }
