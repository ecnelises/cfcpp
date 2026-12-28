/* cf-test
purpose = "Expand converted constants as arguments of another concept."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_constants.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_constants;
int main() { return test<2, 1, 3>(); }
