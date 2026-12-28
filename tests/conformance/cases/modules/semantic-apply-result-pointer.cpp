/* cf-test
purpose = "The explicit portion of a return type constraint can contain a pointer expansion."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_result_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_result_pointer;
int main() { return test<int, short>(); }
