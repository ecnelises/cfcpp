/* cf-test
purpose = "Preserve rvalue reference layers in a concept argument expansion."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_rvalue.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_rvalue;
int main() { return test<int, short>(); }
