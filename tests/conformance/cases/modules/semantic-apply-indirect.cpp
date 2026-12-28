/* cf-test
purpose = "Expand both pointer layers of a concept argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_indirect.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_indirect;
int main() { return test<int, short>(); }
