/* cf-test
purpose = "Combine one selected element with its entire pack inside the same expanded type pattern."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_nested;
int main() { return test<int, short>(); }
