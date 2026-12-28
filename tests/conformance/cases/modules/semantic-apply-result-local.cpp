/* cf-test
purpose = "An expanded value in a compound requirement can use a requirement-local expression."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_result_local.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_result_local;
int main() { return test<int, short>(); }
