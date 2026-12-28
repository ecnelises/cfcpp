/* cf-test
purpose = "Use the requirement-local variable in an expanded decltype on a return type constraint."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_result_decltype.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_result_decltype;
int main() { return test<int, short>(); }
