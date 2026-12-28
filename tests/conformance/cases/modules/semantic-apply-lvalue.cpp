/* cf-test
purpose = "Substitute a pack of lvalue reference types into a concept."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_lvalue.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_lvalue;
int main() { return test<int, short>(); }
