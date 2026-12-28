/* cf-test
purpose = "Expand a pointer declarator inside an imported type argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_pointer;
int main() { return test<int, short>(); }
