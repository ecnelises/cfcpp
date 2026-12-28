/* cf-test
purpose = "The return type constraint takes the expression type before its explicit value pack."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_result_kind.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_result_kind;
int main() { return test<int, short>(); }
