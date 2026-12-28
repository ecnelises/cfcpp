/* cf-test
purpose = "Two expansions of the same pack each start at its first element."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_repeat.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_repeat;
int main() { return test<int, short>(); }
