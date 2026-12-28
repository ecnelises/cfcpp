/* cf-test
purpose = "An explicit integer conversion contains the pack use in a concept argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_cast.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_cast;
int main() { return test<int, short>(); }
