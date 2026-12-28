/* cf-test
purpose = "Retain the implicit expression type before a pack of additional type arguments."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_result.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_result;
int main() { return test<int, short>(); }
