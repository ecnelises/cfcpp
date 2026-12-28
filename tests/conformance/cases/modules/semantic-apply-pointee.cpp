/* cf-test
purpose = "Use a pack of pointers to const elements in an imported concept application."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_pointee.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_pointee;
int main() { return test<int, short>(); }
