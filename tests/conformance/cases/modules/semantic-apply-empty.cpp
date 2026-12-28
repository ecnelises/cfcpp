/* cf-test
purpose = "A type expansion can fill an imported concept-id with zero arguments."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_empty;
int main() { return test<>(); }
