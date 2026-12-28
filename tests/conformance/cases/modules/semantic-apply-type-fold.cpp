/* cf-test
purpose = "Select individual types in an outer fold while expanding the entire pack in its operand."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_type_fold.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_type_fold;
int main() { return test<int, short>(); }
